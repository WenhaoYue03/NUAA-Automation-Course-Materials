% mfcs_vs_cas.m  —— MFCS vs CAS 控制效果对比分析（完整版，适合报告）
% 功能：自动检测 MFCS/CAS 数据，输出时域指标、解耦性能对比，
%       并生成多个独立图形用于实验报告。

fprintf('\n========================================\n');
fprintf('  MFCS vs CAS 控制效果对比报告\n');
fprintf('========================================\n');

%% ===== 1. 自动检测可用数据 =====
has_mfcs = false; has_cas = false;

% MFCS 数据检测
if exist('xx_mfcs', 'var')
    fprintf('检测到 MFCS 数据: xx_mfcs\n');
    xx_m = xx_mfcs; t_m = t_mfcs;
    if exist('xx1_mfcs','var'), xx1_m = xx1_mfcs; has_xx1 = true; else, has_xx1 = false; end
    has_mfcs = true;
elseif exist('xx','var') && exist('xx1','var')
    fprintf('检测到 MFCS 数据: xx, xx1, t\n');
    xx_m = xx; xx1_m = xx1; t_m = t; has_xx1 = true;
    has_mfcs = true;
end

% CAS 数据检测
if exist('CAS','var')
    fprintf('检测到 CAS 数据: CAS\n');
    cas_raw = squeeze(CAS);
    if size(cas_raw,2)==9
        xx_c = cas_raw.';
    else
        xx_c = cas_raw;
    end
    if exist('t','var') && length(t)==size(xx_c,2)
        t_c = t(:).';
    else
        t_c = 0:size(xx_c,2)-1;
    end
    has_cas = true;
elseif exist('xx_cas','var')
    fprintf('检测到 CAS 数据: xx_cas\n');
    xx_c = xx_cas; t_c = t_cas;
    has_cas = true;
end

if ~has_mfcs && ~has_cas
    error('未检测到任何数据！请先运行仿真并保存数据到工作区。');
end

%% ===== 2. 数据预处理 =====
if has_mfcs
    [xx_m, t_m, ~] = preprocess_data(xx_m, 9);
    if has_xx1, xx1_m = preprocess_data(xx1_m, 4); end
    theta_m = xx_m(4,:); phi_m = xx_m(5,:); psi_m = xx_m(6,:);
    q_m = xx_m(7,:); p_m = xx_m(8,:); r_m = xx_m(9,:);
    w_m = xx_m(3,:);
    resp_all_m = [theta_m; phi_m; r_m; w_m];
end

if has_cas
    [xx_c, t_c, ~] = preprocess_data(xx_c, 9);
    theta_c = xx_c(4,:); phi_c = xx_c(5,:); psi_c = xx_c(6,:);
    q_c = xx_c(7,:); p_c = xx_c(8,:); r_c = xx_c(9,:);
    w_c = xx_c(3,:);
    resp_all_c = [theta_c; phi_c; r_c; w_c];
end

channel_names = {'俯仰 \theta', '滚转 \phi', '偏航 r/\psi', '垂速 w'};
colors_mfcs = {[0 0.2 0.8], [0.8 0 0], [0 0.6 0], [0.6 0 0.6]};
colors_cas  = {[0.4 0.6 1], [1 0.4 0.4], [0.2 0.8 0.2], [1 0.4 1]};

resp_m = {theta_m, phi_m, r_m, w_m};
resp_c = {theta_c, phi_c, r_c, w_c};

%% ===== 3. 计算性能指标 =====
fprintf('\n--- 时域响应指标对比 ---\n');
fprintf('%-14s %-10s %-10s %-10s %-10s\n', '通道', '指标', 'MFCS', 'CAS', '优胜');
fprintf('%s\n', repmat('-',1,60));

tr_m = zeros(1,4); ts_m = zeros(1,4); os_m = zeros(1,4);
tr_c = zeros(1,4); ts_c = zeros(1,4); os_c = zeros(1,4);

for ch = 1:4
    [tr_m(ch), ts_m(ch), os_m(ch)] = step_metrics(t_m, resp_m{ch});
    [tr_c(ch), ts_c(ch), os_c(ch)] = step_metrics(t_c, resp_c{ch});

    fprintf('%-14s 上升时间:  %7.3fs  %7.3fs  ', channel_names{ch}, tr_m(ch), tr_c(ch));
    if tr_m(ch) < tr_c(ch), fprintf('MFCS\n'); else, fprintf('CAS\n'); end
    fprintf('%-14s 调节时间:  %7.3fs  %7.3fs  ', '', ts_m(ch), ts_c(ch));
    if ts_m(ch) < ts_c(ch), fprintf('MFCS\n'); else, fprintf('CAS\n'); end
    if os_m(ch) >= 0
        fprintf('%-14s 超调量:    %6.1f%%   %6.1f%%   ', '', os_m(ch), os_c(ch));
        if os_m(ch) < os_c(ch), fprintf('MFCS\n'); else, fprintf('CAS\n'); end
    end
end

% 解耦性能
cm_m = coupling_matrix(resp_all_m);
cm_c = coupling_matrix(resp_all_c);
couple_m = zeros(1,4); couple_c = zeros(1,4);
for ch = 1:4
    idx = setdiff(1:4, ch);
    couple_m(ch) = max(cm_m(idx, ch));
    couple_c(ch) = max(cm_c(idx, ch));
end

fprintf('\n--- 解耦性能对比 (最大交叉耦合 %%) ---\n');
fprintf('%-14s %10s %10s %10s\n', '通道', 'MFCS', 'CAS', '改善');
for ch = 1:4
    improv = couple_m(ch)*100 - couple_c(ch)*100;
    fprintf('%-14s %8.1f%%   %8.1f%%   ', channel_names{ch}, couple_m(ch)*100, couple_c(ch)*100);
    if improv > 1, fprintf('MFCS 优 (%.1f%%)\n', improv);
    elseif improv < -1, fprintf('CAS 优 (%.1f%%)\n', -improv);
    else, fprintf('相当\n'); end
end

% 稳态跟踪精度 (仅当有 xx1 时)
if has_mfcs && has_xx1
    fprintf('\n--- 稳态跟踪精度对比 ---\n');
    fprintf('%-14s %10s %10s\n', '通道', 'MFCS误差%', 'CAS误差%');
    for ch = 1:4
        ss_ref = mean(xx1_m(ch, round(0.8*end):end));
        if abs(ss_ref) > 1e-4
            ss_m_act = mean(resp_all_m(ch, round(0.8*end):end));
            ss_c_act = mean(resp_all_c(ch, round(0.8*end):end));
            err_m = abs(ss_m_act - ss_ref)/max(abs(ss_ref),1e-6)*100;
            err_c = abs(ss_c_act - ss_ref)/max(abs(ss_ref),1e-6)*100;
            fprintf('%-14s %9.2f    %9.2f\n', channel_names{ch}, err_m, err_c);
        end
    end
end

%% ===== 4. 可视化（多图分开，适合报告） =====

% ---------- 图1：时域响应对比 ----------
figure('Name',' 阶跃响应对比','Position',[100 100 900 650]);
for ch = 1:4
    subplot(2,2,ch);
    plot(t_m, resp_m{ch}, '-', 'Color', colors_mfcs{ch}, 'LineWidth', 1.8); hold on;
    plot(t_c, resp_c{ch}, '--', 'Color', colors_cas{ch}, 'LineWidth', 1.8);
    xlabel('时间 (s)'); ylabel('幅值');
    title(channel_names{ch});
    legend('MFCS','CAS','Location','best');
    grid on; box on;
end
sgtitle('各通道阶跃响应对比', 'FontSize', 13, 'FontWeight', 'bold');

% ---------- 图2：解耦性能对比 ----------
figure('Name','图2 - 解耦性能','Position',[100 100 600 450]);
bar_data_c = [couple_m'*100, couple_c'*100];
b = bar(bar_data_c);
b(1).FaceColor = [0 0.2 0.8]; b(2).FaceColor = [0.8 0.2 0.2];
set(gca, 'XTickLabel', channel_names);
ylabel('最大交叉耦合 (%)');
title('解耦性能对比 (越低越好)');
legend('MFCS','CAS','Location','northwest');
grid on; box on;
for i = 1:4
    text(i-0.15, bar_data_c(i,1)+1, sprintf('%.1f',bar_data_c(i,1)), ...
        'FontSize',9,'Color',[0 0.2 0.8],'FontWeight','bold');
    text(i+0.15, bar_data_c(i,2)+1, sprintf('%.1f',bar_data_c(i,2)), ...
        'FontSize',9,'Color',[0.8 0.2 0.2],'FontWeight','bold');
end

% ---------- 图3：上升时间对比 ----------
figure('Name','图3 - 响应速度','Position',[100 100 600 450]);
bar_data_r = [tr_m; tr_c]';
b2 = bar(bar_data_r);
b2(1).FaceColor = [0 0.2 0.8]; b2(2).FaceColor = [0.8 0.2 0.2];
set(gca, 'XTickLabel', channel_names);
ylabel('上升时间 10%→90% (s)');
title('响应速度对比 (越低越快)');
legend('MFCS','CAS','Location','northwest');
grid on; box on;
for i = 1:4
    text(i-0.15, bar_data_r(i,1)+0.02, sprintf('%.3f',bar_data_r(i,1)), ...
        'FontSize',9,'Color',[0 0.2 0.8],'FontWeight','bold');
    text(i+0.15, bar_data_r(i,2)+0.02, sprintf('%.3f',bar_data_r(i,2)), ...
        'FontSize',9,'Color',[0.8 0.2 0.2],'FontWeight','bold');
end

% ---------- 图4：归一化响应 ----------
figure('Name','归一化响应形态','Position',[100 100 700 500]);
hold on; legend_entries = {};
for ch = 1:4
    resp_m_n = normalize_response(t_m, resp_m{ch});
    resp_c_n = normalize_response(t_c, resp_c{ch});
    if ~isempty(resp_m_n)
        plot(t_m, resp_m_n, '-', 'Color', colors_mfcs{ch}, 'LineWidth',1.5);
        legend_entries{end+1} = [channel_names{ch} ' MFCS'];
    end
    if ~isempty(resp_c_n)
        plot(t_c, resp_c_n, '--', 'Color', colors_cas{ch}, 'LineWidth',1.5);
        legend_entries{end+1} = [channel_names{ch} ' CAS'];
    end
end
xlabel('时间 (s)'); ylabel('归一化幅值');
title('归一化阶跃响应形态对比');
legend(legend_entries, 'Location', 'best');
grid on; box on;

% ---------- 图5：综合文本总结 ----------
figure('Name','综合总结','Position',[100 100 550 400]);
axis off; hold on;
text(0.05,0.95,'综合对比总结','FontSize',14,'FontWeight','bold','VerticalAlignment','top');
tr_avg_m = mean(tr_m); tr_avg_c = mean(tr_c);
text(0.05,0.80, sprintf('平均上升时间: MFCS=%.3fs, CAS=%.3fs', tr_avg_m, tr_avg_c),'FontSize',11);
if tr_avg_m < tr_avg_c
    text(0.05,0.73,'  → MFCS 响应更快','FontSize',11,'Color',[0 0.2 0.8]);
else
    text(0.05,0.73,'  → CAS 响应更快','FontSize',11,'Color',[0.8 0.2 0.2]);
end
couple_avg_m = mean(couple_m)*100; couple_avg_c = mean(couple_c)*100;
text(0.05,0.60, sprintf('平均最大耦合度: MFCS=%.1f%%, CAS=%.1f%%', couple_avg_m, couple_avg_c),'FontSize',11);
if couple_avg_m < couple_avg_c
    text(0.05,0.53,'  → MFCS 解耦更优','FontSize',11,'Color',[0 0.2 0.8]);
else
    text(0.05,0.53,'  → CAS 解耦更优','FontSize',11,'Color',[0.8 0.2 0.2]);
end
text(0.05,0.38,'MFCS 特点:','FontSize',11,'FontWeight','bold','Color',[0 0.2 0.8]);
text(0.05,0.30,'  - 显式参考模型，响应形状可控','FontSize',10);
text(0.05,0.24,'  - 主动解耦 (G3 矩阵)','FontSize',10);
text(0.05,0.18,'  - 积分控制消除静差','FontSize',10);
text(0.05,0.08,'CAS 特点:','FontSize',11,'FontWeight','bold','Color',[0.8 0.2 0.2]);
text(0.05,0.00,'  - 结构简单，参数易调','FontSize',10);

fprintf('\n========================================\n');
fprintf('  对比完成，共生成 5 个独立图形。\n');
fprintf('  可分别另存为图像插入报告。\n');
fprintf('========================================\n');

%% ===== 辅助函数（必须放在文件末尾） =====

function [data, t_vec, n] = preprocess_data(x, ncols)
    data = squeeze(x);
    if size(data,2) == ncols
        data = data.';
    end
    n = size(data,2);
    t_vec = 0:(n-1);  % 默认时间轴（若未提供真实 t）
end

function [tr, ts, os] = step_metrics(t, resp)
    ss_val = mean(resp(round(0.8*end):end));
    tr = NaN; ts = NaN; os = -1;
    if abs(ss_val) < 1e-5, return; end

    % 上升时间 10%→90%
    idx_10 = find(abs(resp) >= 0.1*abs(ss_val), 1);
    idx_90 = find(abs(resp) >= 0.9*abs(ss_val), 1);
    if ~isempty(idx_10) && ~isempty(idx_90)
        tr = t(idx_90) - t(idx_10);
    end

    % 调节时间 ±2%
    steady_err = abs(resp - ss_val);
    settled = find(steady_err <= 0.02*abs(ss_val), 1, 'last');
    if ~isempty(settled) && settled < length(t)
        ts = t(settled);
    else
        ts = t(end);
    end

    % 超调量
    [peak, ~] = max(abs(resp));
    os = 100 * (peak - abs(ss_val)) / max(abs(ss_val), 1e-6);
    if os < 0, os = 0; end
end

function cm = coupling_matrix(resp_data)
    ss_all = mean(resp_data(:, round(0.8*end):end), 2);
    cm = zeros(4,4);
    for ch = 1:4
        if abs(ss_all(ch)) > 1e-5
            cm(:,ch) = abs(ss_all) / abs(ss_all(ch));
        end
    end
end

function resp_n = normalize_response(t, resp)
    ss_val = mean(resp(round(0.8*end):end));
    if abs(ss_val) < 1e-5 || abs(resp(1) - ss_val) < 1e-6
        resp_n = [];
        return;
    end
    resp_n = (resp - resp(1)) / (ss_val - resp(1));
end