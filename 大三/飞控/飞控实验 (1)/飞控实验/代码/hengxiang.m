% ============================================================
% 飞机侧向飞行控制系统综合设计与仿真
% 内容：
%   1. 侧向模态分析（特征根、固有频率、阻尼比、零极点图）
%   2. 副翼与方向舵自然特性仿真（开环阶跃响应）
%   3. 滚转角单环控制系统设计（根轨迹法）
%   4. 级联航向控制设计（无滚转阻尼器，根轨迹法）
%   5. 方向舵协调控制 LQR 设计（基于状态方程，含 p、r 绘图）
% ============================================================
clc; clear; close all;
load data;

% ==================== 公共参数设置 ====================
A0 = alat;  B0 = blat;
n0 = size(A0,1);  m = size(B0,2);

% 默认侧向状态顺序：[β, p, r, φ]
idx_beta = 1; idx_p = 2; idx_r = 3; idx_phi = 4;
% 检查是否已有偏航角 ψ
if n0 > 4
    has_psi = true;
    idx_psi = 5;
else
    has_psi = false;
end

% ============================================================
% 第一部分：侧向模态分析
% ============================================================
fprintf('\n========== 第一部分：侧向模态分析 ==========\n');
A = A0;
fprintf('侧向系统矩阵 A =\n'); disp(A);

eig_vals = eig(A);
fprintf('\n特征根：\n');
for i = 1:length(eig_vals)
    fprintf('λ_%d = %.5f %+.5fi\n', i, real(eig_vals(i)), imag(eig_vals(i)));
end

% 分离实根与复根
real_roots = eig_vals(imag(eig_vals)==0);
complex_roots = eig_vals(imag(eig_vals)>0);

% 滚转模态（绝对值最大的实根）
[~, idx] = max(abs(real_roots));
fprintf('\n滚转模态根： λ = %.5f\n', real_roots(idx));
real_roots(idx) = [];

% 螺旋模态（最靠近原点的实根）
[~, idx] = min(abs(real_roots));
fprintf('螺旋模态根： λ = %.5f\n', real_roots(idx));

% 荷兰滚模态
if ~isempty(complex_roots)
    lambda_dr = complex_roots(1);
    sigma = -real(lambda_dr);
    omega_d = imag(lambda_dr);
    omega_n = abs(lambda_dr);
    zeta = sigma / omega_n;
    fprintf('荷兰滚模态根： λ = %.5f ± %.5fi\n', real(lambda_dr), omega_d);
    fprintf('  → 阻尼比 ζ = %.5f, 自然频率 ω_n = %.5f\n', zeta, omega_n);
end

% 零极点图
figure('Name', '侧向特征根分布');
plot(real(eig_vals), imag(eig_vals), 'bx', 'MarkerSize', 10, 'LineWidth', 1.5);
grid on; hold on;
xlabel('实轴'); ylabel('虚轴');
title('侧向运动方程特征根分布（零极点图）');
plot([min(real(eig_vals))*1.2, max(real(eig_vals))*1.2], [0,0], 'k-');
plot([0,0], [min(imag(eig_vals))*1.2, max(imag(eig_vals))*1.2], 'k-');
axis equal;
text(real(eig_vals), imag(eig_vals), ...
    arrayfun(@(x) sprintf('λ_{%d}', x), 1:length(eig_vals), 'UniformOutput', false), ...
    'VerticalAlignment','bottom', 'HorizontalAlignment','right');
hold off;

% ============================================================
% 第二部分：副翼与方向舵自然特性仿真（含偏航角）
% ============================================================
fprintf('\n========== 第二部分：开环自然特性仿真 ==========\n');

% 若侧向系统已包含 ψ（n0 > 4），则输出全部状态；否则保持4个
if n0 > 4
    out_names = {'侧滑角 \beta (deg)', ...
                 '滚转角速率 p (deg/s)', ...
                 '偏航角速率 r (deg/s)', ...
                 '滚转角 \phi (deg)', ...
                 '偏航角 \psi (deg)'};
    n_plot = 5;   % 需要绘制的状态数量
else
    out_names = {'侧滑角 \beta (deg)', ...
                 '滚转角速率 p (deg/s)', ...
                 '偏航角速率 r (deg/s)', ...
                 '滚转角 \phi (deg)'};
    n_plot = 4;
end

C = eye(n0); D = zeros(n0, m);
sys = ss(A0, B0, C, D);

t_final_open = 20;
t_open = linspace(0, t_final_open, 500);
u_aileron = [ones(size(t_open)); zeros(size(t_open))]';
u_rudder  = [zeros(size(t_open)); ones(size(t_open))]';

y_aileron = lsim(sys, u_aileron, t_open);
y_rudder  = lsim(sys, u_rudder, t_open);

% --- 副翼阶跃响应图 ---
figure('Name', '副翼单位阶跃响应');
for i = 1:n_plot
    subplot(n_plot,1,i);
    plot(t_open, y_aileron(:,i), 'b-', 'LineWidth', 1.5);
    grid on; ylabel(out_names{i}); xlim([0 t_final_open]);
end
xlabel('时间 (s)');
sgtitle('副翼单位阶跃输入 (\delta_a = 1^\circ, \delta_r = 0)');

% --- 方向舵阶跃响应图 ---
figure('Name', '方向舵单位阶跃响应');
for i = 1:n_plot
    subplot(n_plot,1,i);
    plot(t_open, y_rudder(:,i), 'r-', 'LineWidth', 1.5);
    grid on; ylabel(out_names{i}); xlim([0 t_final_open]);
end
xlabel('时间 (s)');
sgtitle('方向舵单位阶跃输入 (\delta_a = 0, \delta_r = 1^\circ)');

% --- 副翼与方向舵响应对比图 ---
figure('Name', '副翼与方向舵响应对比');
for i = 1:n_plot
    subplot(n_plot,1,i);   % 或改成合适的排列如 5×1 或 3×2
    plot(t_open, y_aileron(:,i), 'b-', t_open, y_rudder(:,i), 'r--', 'LineWidth', 1.5);
    grid on; legend('副翼阶跃', '方向舵阶跃');
    xlabel('时间 (s)'); ylabel(out_names{i});
    xlim([0 t_final_open]);
end
sgtitle('副翼与方向舵阶跃响应对比');
% ============================================================
% 第三部分：滚转角单环控制系统设计（根轨迹法）
% ============================================================
fprintf('\n========== 第三部分：滚转角单环控制（根轨迹）==========\n');
L_p  = A0(idx_p, idx_p);
L_da = B0(idx_p, 1);   % 副翼第1输入
fprintf('导数：L_p = %.4f, L_{δa} = %.4f\n', L_p, L_da);

G_phi_airframe = tf(L_da, [1, -L_p, 0]);  % δa → φ
Act = tf(10, [1 10]);                     % 作动器
G_plant_phi = -1 * G_phi_airframe * Act;  % 根据实际极性可能需要调整

fprintf('被控对象 G_plant(s) = δa_cmd → φ:\n');
tf(G_plant_phi)

figure;
rlocus(G_plant_phi);
sgrid(0.7, []);
title('滚转角控制系统根轨迹 (\delta_{a,cmd} \rightarrow \phi)');
[K_roll, poles_roll] = rlocfind(G_plant_phi);
fprintf('选定增益 K = %.3f\n', K_roll);

dom = poles_roll(imag(poles_roll) > 0.01);
if ~isempty(dom)
    [~, idx_dom] = max(imag(dom));
    p_dom = dom(idx_dom);
    zeta_roll = -real(p_dom)/abs(p_dom);
    wn_roll = abs(p_dom);
    fprintf('主导极点阻尼比 ζ = %.3f, 自然频率 ω_n = %.3f\n', zeta_roll, wn_roll);
end

sys_cl_phi = feedback(K_roll * G_plant_phi, 1);
figure;
step(sys_cl_phi);
grid on; xlabel('时间 (s)'); ylabel('滚转角 \phi (deg)');
title(['滚转角闭环阶跃响应 (K = ', num2str(K_roll), ')']);

% ============================================================
% 第四部分：级联航向控制设计（无滚转阻尼器，根轨迹法）
% ============================================================
fprintf('\n========== 第四部分：级联航向控制（根轨迹）==========\n');
V0 = 100;   % 空速 m/s，请根据实际配平状态修改
g  = 9.81;
s = tf('s');

% 注意：此处重新定义被控对象，可保留第三部分的符号习惯
G_phi_plant_cascade = -1 * tf(L_da, [1, -L_p, 0]) * Act;
fprintf('被控对象 G_phi_plant(s) = δa_cmd → φ:\n');
tf(G_phi_plant_cascade)

% 内环滚转角控制
figure;
rlocus(G_phi_plant_cascade);
sgrid(0.7, []);
title('滚转角内环根轨迹 (\delta_{a,cmd} \rightarrow \phi)');
[Kphi, ~] = rlocfind(G_phi_plant_cascade);
fprintf('选定滚转角增益 K_phi = %.3f\n', Kphi);

G_phi_cl_cascade = feedback(Kphi * G_phi_plant_cascade, 1);
fprintf('\n滚转角闭环传递函数 φ/φ_c:\n');
tf(G_phi_cl_cascade)

% 协调转弯关系
G_phi2psi = (g/V0) / s;
fprintf('\n协调转弯传递函数 (φ → ψ):\n');
tf(G_phi2psi)

% 外环航向控制（局部原点附近视图）
G_psi_open = G_phi_cl_cascade * G_phi2psi;
figure;
rlocus(G_psi_open);
sgrid(0.7, []);
title('外环航向根轨迹 (\phi_c \rightarrow \psi) —— 原点附近局部视图');
xlim([-5, 4]);  ylim([-5, 5]);
[Kpsi_out, ~] = rlocfind(G_psi_open);
fprintf('选定外环航向增益 K_{\psi out} = %.3f\n', Kpsi_out);

G_psi_cl = feedback(Kpsi_out * G_psi_open, 1);
fprintf('\n航向闭环传递函数 (ψ_c → ψ):\n');
tf(G_psi_cl)

% 滚转角响应（从 ψ_c 到 φ）
G_phi_from_psic = feedback(Kpsi_out * G_phi_cl_cascade, G_phi2psi);
t_final_cascade = 40;
[y_psi_cas, t_cas] = step(G_psi_cl, t_final_cascade);
[y_phi_cas, ~] = step(G_phi_from_psic, t_final_cascade);

figure;
yyaxis left;
plot(t_cas, y_psi_cas, 'b', 'LineWidth', 1.5); grid on;
ylabel('\psi (deg)');
yyaxis right;
plot(t_cas, y_phi_cas, 'r', 'LineWidth', 1.5);
ylabel('\phi (deg)');
xlabel('时间 (s)');
title(['航向角与滚转角响应 (\psi_c = 1^\circ)']);
legend('\psi','\phi');

fprintf('\n控制律：\n');
fprintf('δa_cmd = %.3f * ( φ_c - φ )\n', Kphi);
fprintf('φ_c = %.3f * ( ψ_c - ψ )\n', Kpsi_out);
fprintf('协调转弯关系：ψ = ∫ (%.4f * φ) dt\n', g/V0);

% ============================================================
% 第五部分：方向舵协调控制 LQR 设计（状态方程）
% ============================================================
fprintf('\n========== 第五部分：LQR 方向舵协调控制 ==========\n');
% 使用已加载的 A0, B0

% 扩展 ψ (如需要)
if has_psi
    A1 = A0;  B1 = B0;  n1 = n0;
    idx_psi = 5;
else
    A1 = [A0, zeros(n0,1);
          zeros(1,n0)];
    A1(n0+1, idx_r) = 1;
    B1 = [B0; zeros(1,m)];
    n1 = n0 + 1;
    idx_psi = n1;
end

% 扩展积分器 xi_dot = ψ - ψc
C_psi = zeros(1, n1); C_psi(idx_psi) = 1;
A_z = [A1, zeros(n1,1); C_psi, 0];
B_z = [B1; zeros(1, m)];

fprintf('增广系统维度: %d, 输入数: %d\n', size(A_z,1), m);

Q = diag([5, 0.01, 0.01, 1, 1, 0.5]);  % β, p, r, φ, ψ, xi
R = [10 0; 0 100];                      % 副翼、方向舵权重

K_lqr = lqr(A_z, B_z, Q, R);
K_x = K_lqr(:, 1:n1);
K_i = K_lqr(:, n1+1);

fprintf('\nLQR 状态反馈增益 K_x (β, p, r, φ, ψ):\n'); disp(K_x);
fprintf('积分增益 K_i:\n'); disp(K_i);

% 仿真
dt = 0.02; t_end = 300;
t_lqr = 0:dt:t_end; N_lqr = length(t_lqr);
psi_c_lqr = 5;

x = zeros(n1, 1);
xi = 0;
Y = zeros(N_lqr, 5);   % ψ, β, φ, p, r
U = zeros(N_lqr, 2);

for k = 1:N_lqr
    psi = x(idx_psi);
    u = -K_x * x - K_i * xi;
    xi_dot = psi - psi_c_lqr;
    x_dot = A1 * x + B1 * u;
    
    if k > 1
        x  = x  + dt * x_dot;
        xi = xi + dt * xi_dot;
    end
    
    Y(k,:) = [psi, x(idx_beta), x(idx_phi), x(idx_p), x(idx_r)];
    U(k,:) = u';
end

% 绘图
figure;
subplot(3,1,1);
plot(t_lqr, Y(:,1), 'b', 'LineWidth',1.5); grid on;
ylabel('\psi (deg)'); title(['航向角响应 (\psi_c = ' num2str(psi_c_lqr) '°)']);
subplot(3,1,2);
plot(t_lqr, Y(:,2), 'r', 'LineWidth',1.5); grid on;
ylabel('\beta (deg)'); title('侧滑角');
subplot(3,1,3);
plot(t_lqr, Y(:,3), 'g', 'LineWidth',1.5); grid on;
ylabel('\phi (deg)'); xlabel('时间 (s)'); title('滚转角');

figure;
subplot(2,1,1);
plot(t_lqr, U(:,1), 'LineWidth',1.5); grid on;
ylabel('\delta_a (deg)'); title('副翼指令');
subplot(2,1,2);
plot(t_lqr, U(:,2), 'LineWidth',1.5); grid on;
ylabel('\delta_r (deg)'); xlabel('时间 (s)'); title('方向舵指令');

figure;
subplot(2,1,1);
plot(t_lqr, Y(:,4), 'LineWidth',1.5); grid on;
ylabel('p (deg/s)'); title('滚转角速率 p');
subplot(2,1,2);
plot(t_lqr, Y(:,5), 'LineWidth',1.5); grid on;
ylabel('r (deg/s)'); xlabel('时间 (s)'); title('偏航角速率 r');

fprintf('\nLQR 控制律：u = -K_x * [β p r φ ψ]^T - K_i * xi\n');
fprintf('其中 xi = ∫(ψ - ψ_c) dt\n');