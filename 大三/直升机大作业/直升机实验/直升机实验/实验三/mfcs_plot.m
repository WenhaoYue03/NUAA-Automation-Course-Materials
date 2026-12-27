% mfcs_plot.m  —— MFCS 仿真结果绘图（使用 xx 和 xx1 对比）
% 运行顺序: mfcs_param → 运行 mfcs_nw.slx → 本脚本

fprintf('\n========================================\n');
fprintf('  MFCS 仿真结果绘图\n');
fprintf('========================================\n');

% ===== 数据预处理 =====
xx = squeeze(xx);
if size(xx,2) == 9
    xx = xx.';                 % 转置为 9×n
end

t = t(:).';
n = min(length(t), size(xx,2));
t = t(1:n);
xx = xx(:, 1:n);

% 处理 xx1（参考模型输出，4×n）
if exist('xx1','var')
    xx1 = squeeze(xx1);
    if size(xx1,2) == 4
        xx1 = xx1.';          % 转置为 4×n
    end
    n1 = min(length(t), size(xx1,2));
    xx1 = xx1(:, 1:n1);
    t_ref = t(1:n1);          % 时间对齐
else
    xx1 = [];
end

fprintf('数据维度: xx=[%d×%d], xx1=[%d×%d], t=[%d×%d]\n', ...
    size(xx,1), size(xx,2), size(xx1,1), size(xx1,2), size(t,1), size(t,2));

% 提取状态（顺序: u v w θ φ ψ q p r）
u = xx(1,:); v = xx(2,:); w = xx(3,:);
theta = xx(4,:); phi = xx(5,:); psi = xx(6,:);
q = xx(7,:); p = xx(8,:); r = xx(9,:);

% ===== 开始绘图 =====

% ---------- 图1：线速度 ----------
figure('Name','图1 - 线速度响应','Position',[100 100 600 400]);
plot(t, u, 'b-', 'LineWidth', 1.5); hold on;
plot(t, v, 'r-', 'LineWidth', 1.5);
plot(t, w, 'g-', 'LineWidth', 1.5);
xlabel('时间 (s)'); ylabel('速度 (m/s)');
title('线速度响应');
legend('u (前向)', 'v (侧向)', 'w (垂向)', 'Location', 'best');
grid on; box on;

% ---------- 图2：姿态角 ----------
figure('Name','图2 - 姿态角响应','Position',[100 100 600 400]);
plot(t, theta, 'b-', 'LineWidth', 1.5); hold on;
plot(t, phi, 'r-', 'LineWidth', 1.5);
plot(t, psi, 'g-', 'LineWidth', 1.5);
xlabel('时间 (s)'); ylabel('角度 (rad)');
title('姿态角响应');
legend('\theta (俯仰)', '\phi (滚转)', '\psi (偏航)', 'Location', 'best');
grid on; box on;

% ---------- 图3：角速率 ----------
figure('Name','图3 - 角速率响应','Position',[100 100 600 400]);
plot(t, q, 'b-', 'LineWidth', 1.5); hold on;
plot(t, p, 'r-', 'LineWidth', 1.5);
plot(t, r, 'g-', 'LineWidth', 1.5);
xlabel('时间 (s)'); ylabel('角速率 (rad/s)');
title('角速率响应');
legend('q (俯仰)', 'p (滚转)', 'r (偏航)', 'Location', 'best');
grid on; box on;

% ---------- 图4：参考模型姿态跟踪（xx1 vs xx） ----------
figure('Name','图4 - 姿态跟踪','Position',[100 100 600 400]);
if ~isempty(xx1)
    % xx1 输出顺序：假设为 [theta_ref, phi_ref, r_ref, w_ref] 或类似
    % 根据你的模型设定，这里取前两个通道作为姿态参考
    theta_ref = xx1(1,:);
    phi_ref   = xx1(2,:);
    
    plot(t_ref, theta_ref, 'b--', 'LineWidth', 1); hold on;
    plot(t, theta, 'b-', 'LineWidth', 1.5);
    plot(t_ref, phi_ref, 'r--', 'LineWidth', 1);
    plot(t, phi, 'r-', 'LineWidth', 1.5);
    
    legend('\theta_{ref}', '\theta', '\phi_{ref}', '\phi', 'Location', 'best');
    title('参考模型姿态跟踪 (--参考, -实际)');
else
    plot(t, theta, 'b-', 'LineWidth', 1.5); hold on;
    plot(t, phi, 'r-', 'LineWidth', 1.5);
    legend('\theta', '\phi', 'Location', 'best');
    title('姿态响应（无参考数据）');
end
xlabel('时间 (s)'); ylabel('角度 (rad)');
grid on; box on;

% ---------- 图5：各通道姿态角与角速率对比 ----------
figure('Name','图5 - 各通道对比','Position',[100 100 900 650]);

subplot(3,1,1);
plot(t, theta, 'b-', 'LineWidth', 1.5); hold on;
plot(t, q, 'r-', 'LineWidth', 1.5);
xlabel('时间 (s)'); ylabel('幅值');
title('俯仰通道: \theta 与 q');
legend('\theta (rad)', 'q (rad/s)', 'Location', 'best');
grid on; box on;

subplot(3,1,2);
plot(t, phi, 'b-', 'LineWidth', 1.5); hold on;
plot(t, p, 'r-', 'LineWidth', 1.5);
xlabel('时间 (s)'); ylabel('幅值');
title('滚转通道: \phi 与 p');
legend('\phi (rad)', 'p (rad/s)', 'Location', 'best');
grid on; box on;

subplot(3,1,3);
plot(t, psi, 'b-', 'LineWidth', 1.5); hold on;
plot(t, r, 'r-', 'LineWidth', 1.5);
xlabel('时间 (s)'); ylabel('幅值');
title('偏航通道: \psi 与 r');
legend('\psi (rad)', 'r (rad/s)', 'Location', 'best');
grid on; box on;

sgtitle('各通道姿态角与角速率对比', 'FontSize', 13, 'FontWeight', 'bold');

% ---------- 图6：垂向速度 w ----------
figure('Name','图6 - 垂向速度','Position',[100 100 600 400]);
plot(t, w, 'g-', 'LineWidth', 1.5);
xlabel('时间 (s)'); ylabel('w (m/s)');
title('垂向速度响应');
grid on; box on;

fprintf('\n已生成 6 个独立图形，可分别保存用于报告。\n');