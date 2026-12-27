% mfcs_analysis.m  —— MFCS 控制效果分析脚本（多图分开，适合报告）
% 运行顺序: mfcs_param → 运行 mfcs_nw.slx → 本脚本

fprintf('\n========================================\n');
fprintf('  MFCS 控制效果分析报告\n');
fprintf('========================================\n');

% ===== 必要变量检查 =====
if ~exist('G3','var') || ~exist('BD','var')
    error('变量 G3 或 BD 未定义。请先运行 mfcs_param.m 并加载模型工作区。');
end

% ===== 数据预处理 =====
xx = squeeze(xx);
if size(xx,2)==9, xx = xx.'; end

xx1 = squeeze(xx1);
if size(xx1,2)==4, xx1 = xx1.'; end

t_vec = t(:).';
n_pts = min([length(t_vec), size(xx,2), size(xx1,2)]);
t_vec = t_vec(1:n_pts);
xx = xx(:,1:n_pts);
xx1 = xx1(:,1:n_pts);

% 状态提取 (顺序: u v w θ φ ψ q p r)
u = xx(1,:);  v = xx(2,:);  w = xx(3,:);
theta = xx(4,:);  phi = xx(5,:);  psi = xx(6,:);
q = xx(7,:);  p = xx(8,:);  r = xx(9,:);

% 参考模型输出 (4×n)
y_ref = xx1.';            % n×4
ref_time = t_vec(:);

% 实际姿态反馈
if exist('ScopeData2','var') && ~isempty(ScopeData2.time)
    act_time = ScopeData2.time;
    act_signals = ScopeData2.signals;
    y_act = zeros(length(act_time),4);
    for i = 1:min(4,length(act_signals))
        y_act(:,i) = act_signals(i).values;
    end
else
    act_time = t_vec(:);
    y_act = [theta(:), phi(:), r(:), w(:)];
end

fprintf('数据维度: xx=[%d×%d], xx1=[%d×%d], t=[%d]\n', ...
    size(xx,1),size(xx,2),size(xx1,1),size(xx1,2),length(t_vec));

% ===== 1. 通道指令识别 =====
fprintf('\n--- 1. 通道指令识别 ---\n');
channel_names = {'俯仰 (\theta)', '滚转 (\phi)', '偏航 (r/\psi)', '垂向 (w)'};
ss_vals = mean(y_ref(round(0.8*end):end,:));
active_channels = find(abs(ss_vals) > 1e-4);
if isempty(active_channels)
    fprintf('  未检测到有效指令 (所有通道稳态值 ≈ 0)\n');
else
    for k = 1:length(active_channels)
        ch = active_channels(k);
        fprintf('  通道%d - %s (稳态值: %.4f)\n', ch, channel_names{ch}, ss_vals(ch));
    end
end

% ===== 2. 解耦性能分析 =====
fprintf('\n--- 2. 解耦性能分析 ---\n');

% 解耦矩阵数值验证
fprintf('  G3 * BAA 应接近单位阵 (理想解耦):\n');
BAA = [BD(7:9,:); BD(3,:)];
decouple_check = G3 * BAA;
disp(decouple_check);
off_diag = decouple_check - diag(diag(decouple_check));
decouple_metric = max(abs(off_diag(:)));
fprintf('  非对角元素最大值: %.4f (理想=0)\n', decouple_metric);
if decouple_metric < 0.1
    fprintf('  → 解耦矩阵设计良好\n');
else
    fprintf('  → 解耦不完全，存在显著交叉耦合\n');
end

% 时域耦合分析
if ~isempty(active_channels)
    fprintf('  时域交叉耦合评估 (稳态):\n');
    act_ss = mean(y_act(round(0.8*end):end,:));
    for k = 1:length(active_channels)
        ch = active_channels(k);
        fprintf('  激励通道: %s\n', channel_names{ch});
        for j = 1:4
            if j == ch
                ref_ss = mean(y_ref(round(0.8*end):end,j));
                err_pct = 100 * abs(act_ss(j)-ref_ss)/max(abs(ref_ss),1e-6);
                fprintf('    主通道 %-12s: 误差=%.1f%%\n', channel_names{j}, err_pct);
            else
                coupling_ratio = 100 * abs(act_ss(j))/max(abs(act_ss(ch)),1e-6);
                if coupling_ratio > 5
                    fprintf('    *** 耦合 %-12s: 耦合度=%.1f%% [较差]\n', channel_names{j}, coupling_ratio);
                elseif coupling_ratio > 1
                    fprintf('    !   耦合 %-12s: 耦合度=%.1f%% [一般]\n', channel_names{j}, coupling_ratio);
                else
                    fprintf('        耦合 %-12s: 耦合度=%.1f%% [良好]\n', channel_names{j}, coupling_ratio);
                end
            end
        end
    end
end

% ===== 3. 模型跟随性能 =====
fprintf('\n--- 3. 模型跟随性能 ---\n');
if ~isempty(active_channels)
    t_common = linspace(max(ref_time(1),act_time(1)), min(ref_time(end),act_time(end)), ...
                        min(length(ref_time),length(act_time)))';
    for k = 1:length(active_channels)
        ch = active_channels(k);
        ref_interp = interp1(ref_time, y_ref(:,ch), t_common, 'linear');
        act_interp = interp1(act_time, y_act(:,ch), t_common, 'linear');
        tracking_err = act_interp - ref_interp;
        rms_err = sqrt(mean(tracking_err.^2));
        max_err = max(abs(tracking_err));
        peak_ref = max(abs(ref_interp));
        fprintf('\n  【%s】\n', channel_names{ch});
        fprintf('    RMS 跟踪误差: %.4f\n', rms_err);
        fprintf('    最大跟踪误差: %.4f (%.1f%% of peak)\n', max_err, 100*max_err/max(peak_ref,1e-6));
        steady_idx = round(0.7*length(t_common)):length(t_common);
        steady_err = mean(abs(tracking_err(steady_idx)));
        fprintf('    平均稳态误差: %.4f\n', steady_err);
        [peak_val,~] = max(abs(act_interp));
        overshoot = 100*(peak_val - abs(mean(ref_interp(steady_idx))))/max(abs(mean(ref_interp(steady_idx))),1e-6);
        if overshoot>0, fprintf('    超调量: %.1f%%\n', overshoot); end
        try
            ss_val = mean(act_interp(steady_idx));
            idx10 = find(abs(act_interp)>=0.1*abs(ss_val),1);
            idx90 = find(abs(act_interp)>=0.9*abs(ss_val),1);
            if ~isempty(idx10)&&~isempty(idx90)
                fprintf('    上升时间 (10%%→90%%): %.3f s\n', t_common(idx90)-t_common(idx10));
            end
            settled = find(abs(act_interp-ss_val)<=0.02*abs(ss_val),1,'last');
            if ~isempty(settled)&&settled<length(t_common)
                fprintf('    调节时间 (±2%%): %.3f s\n', t_common(settled));
            end
        catch
        end
    end
end

% ===== 4. 频域带宽估计 =====
fprintf('\n--- 4. 各通道带宽估计 ---\n');
resp_map = {theta, phi, r, w};
resp_names = {'俯仰θ','滚转φ','偏航速率r','垂速w'};
for ch = 1:4
    resp = resp_map{ch};
    ss_val = mean(resp(round(0.8*end):end));
    if abs(ss_val) > 1e-4
        idx10 = find(abs(resp)>=0.1*abs(ss_val),1);
        idx90 = find(abs(resp)>=0.9*abs(ss_val),1);
        if ~isempty(idx10)&&~isempty(idx90)&&idx90>idx10
            tr = t_vec(idx90) - t_vec(idx10);
            BW = 0.35/tr;
            fprintf('  %-12s: 上升时间=%.3fs, 估计带宽≈%.2f rad/s (%.2f Hz)\n',resp_names{ch},tr,BW,BW/(2*pi));
        end
    else
        fprintf('  %-12s: 无显著响应，无法估计带宽\n',resp_names{ch});
    end
end

% ===== 5. 总评 =====
fprintf('\n========================================\n');
fprintf('  综合评估\n');
fprintf('========================================\n');
score = 0; max_score = 0;

% 解耦
fprintf('  解耦性能: ');
if decouple_metric < 0.05
    fprintf('优秀 (G3*BAA非对角元 < 0.05)\n'); score = score+2;
elseif decouple_metric < 0.1
    fprintf('良好 (G3*BAA非对角元 < 0.1)\n'); score = score+1;
else
    fprintf('需改进 (G3*BAA非对角元 > 0.1)\n');
end
max_score = max_score+2;

% 稳态跟踪
fprintf('  稳态跟踪: ');
if ~isempty(active_channels)
    steady_errors = zeros(1,length(active_channels));
    for k = 1:length(active_channels)
        ch = active_channels(k);
        ref_ss = mean(y_ref(round(0.8*end):end,ch));
        act_ss = mean(y_act(round(0.8*end):end,ch));
        steady_errors(k) = abs(act_ss - ref_ss)/max(abs(ref_ss),1e-6);
    end
    avg_steady_err = mean(steady_errors)*100;
    if avg_steady_err < 2
        fprintf('优秀 (稳态误差 < 2%%)\n'); score = score+2;
    elseif avg_steady_err < 5
        fprintf('良好 (稳态误差 < 5%%)\n'); score = score+1;
    else
        fprintf('需改进 (稳态误差 = %.1f%%)\n', avg_steady_err);
    end
    max_score = max_score+2;
else
    fprintf('无法评估 (激励不足)\n');
end

% 通道隔离
fprintf('  通道隔离: ');
if ~isempty(active_channels)
    coupling_ratios = [];
    act_ss_all = mean(y_act(round(0.8*end):end,:));
    for k = 1:length(active_channels)
        ch = active_channels(k);
        for j = 1:4
            if j~=ch
                coupling_ratios(end+1) = abs(act_ss_all(j))/max(abs(act_ss_all(ch)),1e-6);
            end
        end
    end
    max_coupling = max(coupling_ratios)*100;
    if max_coupling < 2
        fprintf('优秀 (交叉耦合 < 2%%)\n'); score = score+2;
    elseif max_coupling < 5
        fprintf('良好 (交叉耦合 < 5%%)\n'); score = score+1;
    else
        fprintf('需改进 (最大交叉耦合 = %.1f%%)\n', max_coupling);
    end
    max_score = max_score+2;
else
    fprintf('无法评估 (激励不足)\n');
end

fprintf('\n  总评: %d / %d\n', score, max_score);
if score >= max_score*0.8 && max_score>0
    fprintf('  → MFCS 控制效果优良\n');
elseif score >= max_score*0.5 && max_score>0
    fprintf('  → MFCS 控制效果一般，建议调整 G4/G5/R 参数\n');
elseif max_score>0
    fprintf('  → 建议检查参数设置，或增大指令信号重新仿真\n');
else
    fprintf('  → 建议在 Constant 模块中设置非零指令值后重新仿真\n');
end

fprintf('\n【参数调整建议】\n');
fprintf('  G5 增大 → 加快外环响应速度，但可能引入超调\n');
fprintf('  G4 增大 → 增强积分作用，消除稳态误差\n');
fprintf('  R  增大 → 增强对应通道的控制权重\n');
fprintf('  解耦效果主要取决于 G3 精度 (模型线性化质量)\n');
fprintf('========================================\n');

% ===== 6. 可视化（拆分为多个独立图形，适合报告） =====
actual_data = {theta, phi, r, w};

% ---------- 图1：各通道参考-实际跟随对比 ----------
figure('Name','模型跟随响应','Position',[100 100 900 650]);
for ch = 1:4
    subplot(2,2,ch);
    plot(t_vec, y_ref(:,ch), 'b--', 'LineWidth', 1); hold on;
    plot(t_vec, actual_data{ch}, 'r-', 'LineWidth', 1.5);
    ss_ref = mean(y_ref(round(0.8*end):end,ch));
    ss_act = mean(actual_data{ch}(round(0.8*end):end));
    if abs(ss_ref) > 1e-4
        yline(ss_ref, 'b--', 'LineWidth', 0.5);
        text(t_vec(end)*0.6, ss_ref*1.1, sprintf('err=%.4f', abs(ss_act-ss_ref)), 'FontSize', 8);
    end
    xlabel('时间 (s)'); ylabel('幅值');
    title(sprintf('%s (--参考, -实际)', channel_names{ch}));
    legend('参考', '实际', 'Location', 'best');
    grid on; box on;
end
sgtitle('各通道参考模型跟随响应', 'FontSize', 13, 'FontWeight', 'bold');

% ---------- 图2：跟踪误差曲线 ----------
figure('Name','跟踪误差','Position',[100 100 700 450]);
if ~isempty(active_channels)
    colors = {'b', 'r', 'g', 'm'};
    hold on;
    for k = 1:length(active_channels)
        ch = active_channels(k);
        err = actual_data{ch}(:)' - y_ref(:,ch)';
        plot(t_vec, err, [colors{ch} '-'], 'LineWidth', 1.5);
    end
    legend(arrayfun(@(c) channel_names{c}, active_channels, 'UniformOutput', false), 'Location', 'best');
else
    text(0.3, 0.5, '激励不足，无跟踪数据', 'FontSize', 12);
end
xlabel('时间 (s)'); ylabel('跟踪误差');
title('各通道跟踪误差');
grid on; box on;

% ---------- 图3：解耦矩阵数值验证 (热力图) ----------
figure('Name','解耦矩阵验证','Position',[100 100 550 500]);
imagesc(decouple_check);
colorbar; colormap('jet'); caxis([-0.2 1.2]);
title('G3 × BAA (理想=单位阵)');
xlabel('输入通道'); ylabel('输出通道');
set(gca, 'XTick', 1:4, 'YTick', 1:4);
for i = 1:4
    for j = 1:4
        text(j, i, sprintf('%.3f', decouple_check(i,j)), ...
            'HorizontalAlignment', 'center', 'FontSize', 9, 'FontWeight', 'bold');
    end
end
box on;

% ---------- 图4：稳态交叉耦合柱状图 ----------
figure('Name','时域交叉耦合','Position',[100 100 600 450]);
if ~isempty(active_channels)
    act_ss = mean(y_act(round(0.8*end):end,:));
    coupling_mat = zeros(4,4);
    for ch = 1:4
        if abs(act_ss(ch)) > 1e-4
            coupling_mat(:,ch) = abs(act_ss(:)) / max(abs(act_ss(ch)), 1e-6);
        end
    end
    bar(coupling_mat);
    set(gca, 'XTickLabel', channel_names);
    title('稳态耦合矩阵 (列=激励通道)');
    legend(channel_names, 'Location', 'bestoutside');
    ylabel('归一化稳态响应');
    grid on; box on;
else
    axis off; text(0.3, 0.5, '激励不足', 'FontSize', 12);
end

% ---------- 图5：归一化阶跃响应 ----------
figure('Name','归一化响应形态','Position',[100 100 700 450]);
hold on;
for ch = 1:4
    resp = actual_data{ch};
    ss_val = mean(resp(round(0.8*end):end));
    if abs(ss_val) > 1e-4
        resp_norm = (resp - resp(1)) / (ss_val - resp(1));
        plot(t_vec, resp_norm, 'LineWidth', 1.5);
    end
end
xlabel('时间 (s)'); ylabel('归一化幅值');
title('各通道归一化阶跃响应');
legend(channel_names, 'Location', 'best');
grid on; box on;

fprintf('\n已生成 5 个独立图形，可分别保存用于报告。\n');