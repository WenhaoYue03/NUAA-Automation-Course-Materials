%% ============ 直升机 CAS 控制律设计与多组参数对比 ============
% 优化使用短仿真（8s），最终绘图使用长仿真（20s）
clear; close all; clc;

%% 1. 直升机状态空间模型
A = [-0.0368 -0.0745 -0.0049 -0.5019  2.048   0.0012 -0.0001 -9.817   0;
     -0.0039 -0.1457 -0.0034 -0.4910 -0.1631 -5.2532  9.8283  0.0114  0;
     -0.1799  0.0163 -0.3727  0.1273  5.3718  0.0037  0.4058 -0.2255  0;
      0.0561  0.2864  0.0472 -3.8508 -1.0212 -0.3453 -0.0480 -0.0008  0;
      0.0253 -0.0118  0.0060  0.5254 -2.2920 -0.0014 -0.0003  0.1165  0;
      0.0256  0.6797  0.0299 -0.2106  0.0074 -1.2869 -0.1799 -0.0001  0;
      0       0       0       0.9996 -0.0012  0.0282 -0.0001  0.0009  0;
      0       0       0      -0.0414  0.9991  0.0414 -0.0014  0       0;
      0       0       0      -0.0282 -0.0414  0.9987 -0.0022  0.0005  0];

A(1:3,:) = A(1:3,:) / 57.3;
new_order = [1,2,3,8,7,9,5,4,6];
A = A(new_order, new_order);

B = [12.4142 -2.5170 -0.0011  0.9862;
      0.0143  9.9015  5.9358 -0.2937;
     -0.2115  0.4359  0.0067 -71.7789;
      0.1962 60.0038 -7.0150  5.8307;
    -13.2818  2.6202  0.0021  1.7753;
      0.2815  4.9544 -26.3044 18.7880;
      0       0       0       0;
      0       0       0       0;
      0       0       0       0] / 57.3;
B = B(new_order, :);

C = eye(9); D = zeros(9,4);
sys_ol = ss(A, B, C, D);
sys_ol.StateName = {'u','v','w','p','q','r','phi','theta','psi'};
sys_ol.InputName = {'delta_lon','delta_lat','delta_ped','delta_col'};
sys_ol.OutputName = sys_ol.StateName;

%% 2. 三组增益定义
% 初始手动参数
Kth0_init  = 20;   Kq0_init   = 2;
Kphi0_init = 10;   Kp0_init   = 0.5;
Kpsi0_init = 50;   Kr0_init   = 12;
Kw0_init   = 5;    Kw_d0_init = 1;

% Simulink 优化参数
Kth_sim  = 31.781;   Kq_sim   = 11.045;
Kphi_sim = 38;       Kp_sim   = 10;
Kpsi_sim = 100;      Kr_sim   = 52.409;
Kw_sim   = 4.0021;   Kw_d_sim = 1.0784;

%% 3. 增广系统与仿真时长设置
tau = 0.05;
Ad = -1/tau;  Bd = 1;  Cd = -1/tau;  Dd = 1/tau;
A_aug = [sys_ol.A,                zeros(9,1);
         Bd * sys_ol.C(3,:),      Ad];
B_aug = [sys_ol.B;
         Bd * sys_ol.D(3,:)];
C_aug = [sys_ol.C,                zeros(9,1);
         Dd * sys_ol.C(3,:),      Cd];
D_aug = [sys_ol.D;
         Dd * sys_ol.D(3,:)];

% 重要：分离优化仿真时长和最终绘图仿真时长
t_opt_end = 8;               % 优化用的仿真终止时间（短）
t_plot_end = 20;             % 最终绘图用的仿真终止时间（长）
dt = 0.01;
t_sim_opt = 0:dt:t_opt_end;  % 用于 fmincon 评估
t_sim_plot = 0:dt:t_plot_end;% 用于最终响应绘制

% 固定参数打包（优化用 t_sim_opt）
params.A_aug = A_aug; params.B_aug = B_aug;
params.C_aug = C_aug; params.D_aug = D_aug;
params.Kth0 = Kth0_init; params.Kq0 = Kq0_init;
params.Kphi0 = Kphi0_init; params.Kp0 = Kp0_init;
params.Kpsi0 = Kpsi0_init; params.Kr0 = Kr0_init;
params.Kw0 = Kw0_init; params.Kw_d0 = Kw_d0_init;
params.t_sim = t_sim_opt;   % 注意：评估函数内部使用这个短时长

%% 4. 工具函数（与之前相同，仅传入参数中包含的 t_sim）
function sys_cl = build_closed_loop(Kth,Kq,Kphi,Kp,Kpsi,Kr,Kw,Kwd, ...
                                    A_aug,B_aug,C_aug,D_aug)
    K_mat = zeros(4,10);
    K_mat(1,8) = -Kth;   K_mat(1,5) = -Kq;
    K_mat(2,7) = -Kphi;  K_mat(2,4) = -Kp;
    K_mat(3,9) = -Kpsi;  K_mat(3,6) = -Kr;
    K_mat(4,3) = -Kw;    K_mat(4,10) = -Kwd;

    F_mat = zeros(4,4);
    F_mat(1,1) = Kth;    F_mat(2,2) = Kphi;
    F_mat(3,3) = Kpsi;   F_mat(4,4) = Kw;

    A_cl = A_aug - B_aug * K_mat;
    B_cl = B_aug * F_mat;
    C_cl = C_aug(1:9, :);
    D_cl = D_aug(1:9, :);
    sys_cl = ss(A_cl, B_cl, C_cl, D_cl);
end

function perf = eval_step(channel, gains, params)
    Kth0 = params.Kth0; Kq0 = params.Kq0;
    Kphi0 = params.Kphi0; Kp0 = params.Kp0;
    Kpsi0 = params.Kpsi0; Kr0 = params.Kr0;
    Kw0 = params.Kw0; Kw_d0 = params.Kw_d0;

    Kth = Kth0; Kq = Kq0; Kphi = Kphi0; Kp = Kp0;
    Kpsi = Kpsi0; Kr = Kr0; Kw = Kw0; Kwd = Kw_d0;
    
    switch channel
        case 'pitch'
            Kth = gains(1); Kq = gains(2);
        case 'roll'
            Kphi = gains(1); Kp = gains(2);
        case 'yaw'
            Kpsi = gains(1); Kr = gains(2);
        case 'heave'
            Kw = gains(1); Kwd = gains(2);
    end
    
    sys_cl = build_closed_loop(Kth,Kq,Kphi,Kp,Kpsi,Kr,Kw,Kwd, ...
                               params.A_aug,params.B_aug,params.C_aug,params.D_aug);
    
    t_sim = params.t_sim;  % 使用短时长（8秒）
    N = length(t_sim);
    
    r = zeros(N,4);
    switch channel
        case 'pitch';   r(:,1) = 5; ref = 5;
        case 'roll';    r(:,2) = 5; ref = 5;
        case 'yaw';     r(:,3) = 10; ref = 10;
        case 'heave';   r(:,4) = 1; ref = 1;
    end
    
    x0 = zeros(size(sys_cl.A,1),1);
    y = lsim(sys_cl, r, t_sim, x0);
    
    switch channel
        case 'pitch'; resp = y(:,8);
        case 'roll';  resp = y(:,7);
        case 'yaw';   resp = y(:,9);
        case 'heave'; resp = y(:,3);
    end
    
    ss_val = mean(resp(round(0.9*N):N));
    [peak,~] = max(resp);
    OS = 0;
    if abs(ss_val) > 1e-6
        OS = (peak - ss_val)/abs(ss_val)*100;
    end
    
    settle_band = 0.02*abs(ref);
    settled = abs(resp - ref) <= settle_band;
    idx_last = find(~settled, 1, 'last');
    if isempty(idx_last)
        Ts = 0;
    else
        Ts = t_sim(min(idx_last+1, N));
    end
    
    ess = abs(ss_val - ref);
    J = 0.4*(OS/100) + 0.4*(Ts/5) + 0.2*(ess/ref);
    
    perf.OS = OS; perf.Ts = Ts; perf.ess = ess; perf.J = J;
    perf.resp = resp; perf.t = t_sim;
end

%% 5. 构建三组闭环系统
sys_cl_init = build_closed_loop(Kth0_init,Kq0_init,Kphi0_init,Kp0_init,...
                                Kpsi0_init,Kr0_init,Kw0_init,Kw_d0_init,...
                                A_aug,B_aug,C_aug,D_aug);
sys_cl_sim  = build_closed_loop(Kth_sim,Kq_sim,Kphi_sim,Kp_sim,...
                                Kpsi_sim,Kr_sim,Kw_sim,Kw_d_sim,...
                                A_aug,B_aug,C_aug,D_aug);

%% 6. MATLAB fmincon 自动优化（使用短仿真时长）
opts = optimoptions('fmincon','Display','iter','Algorithm','sqp','MaxFunctionEvaluations',500);

% 俯仰
obj_pitch = @(x) eval_step('pitch', x, params).J;
nonlcon_pitch = @(x) deal( ...
    [eval_step('pitch', x, params).OS - 5;
     eval_step('pitch', x, params).Ts - 2;
     eval_step('pitch', x, params).ess - 0.5], []);
[x_pitch, ~] = fmincon(obj_pitch, [Kth0_init,Kq0_init], [],[],[],[], [0.1,0.1], [100,50], nonlcon_pitch, opts);
Kth_opt = x_pitch(1); Kq_opt = x_pitch(2);

% 滚转
obj_roll = @(x) eval_step('roll', x, params).J;
nonlcon_roll = @(x) deal( ...
    [eval_step('roll', x, params).OS - 5;
     eval_step('roll', x, params).Ts - 2;
     eval_step('roll', x, params).ess - 0.5], []);
[x_roll, ~] = fmincon(obj_roll, [Kphi0_init,Kp0_init], [],[],[],[], [0.1,0.1], [100,50], nonlcon_roll, opts);
Kphi_opt = x_roll(1); Kp_opt = x_roll(2);

% 偏航
obj_yaw = @(x) eval_step('yaw', x, params).J;
nonlcon_yaw = @(x) deal( ...
    [eval_step('yaw', x, params).OS - 5;
     eval_step('yaw', x, params).Ts - 2;
     eval_step('yaw', x, params).ess - 0.5], []);
[x_yaw, ~] = fmincon(obj_yaw, [Kpsi0_init,Kr0_init], [],[],[],[], [0.1,0.1], [200,100], nonlcon_yaw, opts);
Kpsi_opt = x_yaw(1); Kr_opt = x_yaw(2);

% 垂向
obj_heave = @(x) eval_step('heave', x, params).J;
nonlcon_heave = @(x) deal( ...
    [eval_step('heave', x, params).OS - 5;
     eval_step('heave', x, params).Ts - 5;
     eval_step('heave', x, params).ess - 0.2], []);
[x_heave, ~] = fmincon(obj_heave, [Kw0_init,Kw_d0_init], [],[],[],[], [0.1,0.1], [50,20], nonlcon_heave, opts);
Kw_opt = x_heave(1); Kwd_opt = x_heave(2);

% MATLAB 优化闭环系统
sys_cl_opt = build_closed_loop(Kth_opt,Kq_opt,Kphi_opt,Kp_opt,...
                                Kpsi_opt,Kr_opt,Kw_opt,Kwd_opt,...
                                A_aug,B_aug,C_aug,D_aug);

%% 7. 最终对比仿真（使用长仿真时间 t_sim_plot）
t = t_sim_plot;
N = length(t);
r_pitch = [5*ones(N,1), zeros(N,3)];
r_roll  = [zeros(N,1), 5*ones(N,1), zeros(N,2)];
r_yaw   = [zeros(N,2), 10*ones(N,1), zeros(N,1)];
r_heave = [zeros(N,3), 1*ones(N,1)];

y_pitch_init = lsim(sys_cl_init, r_pitch, t);
y_roll_init  = lsim(sys_cl_init, r_roll, t);
y_yaw_init   = lsim(sys_cl_init, r_yaw, t);
y_heave_init = lsim(sys_cl_init, r_heave, t);

y_pitch_opt = lsim(sys_cl_opt, r_pitch, t);
y_roll_opt  = lsim(sys_cl_opt, r_roll, t);
y_yaw_opt   = lsim(sys_cl_opt, r_yaw, t);
y_heave_opt = lsim(sys_cl_opt, r_heave, t);

y_pitch_sim = lsim(sys_cl_sim, r_pitch, t);
y_roll_sim  = lsim(sys_cl_sim, r_roll, t);
y_yaw_sim   = lsim(sys_cl_sim, r_yaw, t);
y_heave_sim = lsim(sys_cl_sim, r_heave, t);

%% 8. 绘图对比（20 秒）
figure('Position',[100,100,900,700]);
subplot(2,2,1);
plot(t, y_pitch_init(:,8), 'b--', ...
     t, y_pitch_opt(:,8),  'r-', ...
     t, y_pitch_sim(:,8),  'g-.', 'LineWidth',1.5);
grid on; legend('Initial','MATLAB opt','Simulink opt','Location','best');
title('Pitch channel'); ylabel('\theta (deg)'); xlabel('Time (s)');

subplot(2,2,2);
plot(t, y_roll_init(:,7), 'b--', ...
     t, y_roll_opt(:,7),  'r-', ...
     t, y_roll_sim(:,7),  'g-.', 'LineWidth',1.5);
grid on; legend('Initial','MATLAB opt','Simulink opt','Location','best');
title('Roll channel'); ylabel('\phi (deg)'); xlabel('Time (s)');

subplot(2,2,3);
plot(t, y_yaw_init(:,9), 'b--', ...
     t, y_yaw_opt(:,9),  'r-', ...
     t, y_yaw_sim(:,9),  'g-.', 'LineWidth',1.5);
grid on; legend('Initial','MATLAB opt','Simulink opt','Location','best');
title('Yaw channel'); ylabel('\psi (deg)'); xlabel('Time (s)');

subplot(2,2,4);
plot(t, y_heave_init(:,3), 'b--', ...
     t, y_heave_opt(:,3),  'r-', ...
     t, y_heave_sim(:,3),  'g-.', 'LineWidth',1.5);
grid on; legend('Initial','MATLAB opt','Simulink opt','Location','best');
title('Heave channel'); ylabel('w (m/s)'); xlabel('Time (s)');

sgtitle('CAS Step Response (20 s final plot, 8 s optimization)');

%% 9. 增益对比表
fprintf('\n========== 三组增益对比 ==========\n');
fprintf('参数\t初始\t\tMATLAB优化\tSimulink优化\n');
fprintf('Kth\t%-8.2f\t%-8.2f\t%-8.2f\n', Kth0_init, Kth_opt, Kth_sim);
fprintf('Kq \t%-8.2f\t%-8.2f\t%-8.2f\n', Kq0_init, Kq_opt, Kq_sim);
fprintf('Kphi\t%-8.2f\t%-8.2f\t%-8.2f\n', Kphi0_init, Kphi_opt, Kphi_sim);
fprintf('Kp \t%-8.2f\t%-8.2f\t%-8.2f\n', Kp0_init, Kp_opt, Kp_sim);
fprintf('Kpsi\t%-8.2f\t%-8.2f\t%-8.2f\n', Kpsi0_init, Kpsi_opt, Kpsi_sim);
fprintf('Kr \t%-8.2f\t%-8.2f\t%-8.2f\n', Kr0_init, Kr_opt, Kr_sim);
fprintf('Kw \t%-8.2f\t%-8.2f\t%-8.2f\n', Kw0_init, Kw_opt, Kw_sim);
fprintf('Kwd\t%-8.2f\t%-8.2f\t%-8.2f\n', Kw_d0_init, Kwd_opt, Kw_d_sim);