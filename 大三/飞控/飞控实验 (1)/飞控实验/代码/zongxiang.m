% ============================================================
% 飞行控制系统实验：纵向模态分析与俯仰角控制系统设计
% ============================================================
load data.mat
%% 数据加载
A = alon;                        % 5×5 系统矩阵
B = blon;                        % 控制输入矩阵（两列：升降舵、油门）

%% ============== 1. 纵向模态分析 ===========================
fprintf('==================== 纵向模态分析 ====================\n');
[eigVec, eigValDiag] = eig(A);
eigVal = diag(eigValDiag);
n = length(eigVal);
report = cell(n,1);

for i = 1:n
    lambda = eigVal(i);
    fprintf('特征值%2d : %10.6f %+10.6fi\n', i, real(lambda), imag(lambda));
    if abs(imag(lambda)) > 1e-6               % 复根 → 振荡模态
        wn = abs(lambda);
        zeta = -real(lambda)/wn;
        fprintf('  自然频率 ω_n = %.6f rad/s，阻尼比 ζ = %.6f\n', wn, zeta);
        if wn > 0.5
            mtype = '短周期';
        else
            mtype = '长周期（沉浮）';
        end
        fprintf('  模态类型：%s\n', mtype);
        report{i} = sprintf('λ=%.4f±%.4fi | ω_n=%.4f | ζ=%.4f | %s', ...
            real(lambda), abs(imag(lambda)), wn, zeta, mtype);
    else                                     % 实根 → 非周期模态
        tau = -1/real(lambda);
        fprintf('  实根，时间常数 τ = %.4f s\n', tau);
        if abs(real(lambda)) < 0.05
            mtype = '高度衰减模态（非周期）';
        else
            mtype = '非周期模态';
        end
        fprintf('  模态类型：%s\n', mtype);
        report{i} = sprintf('λ=%.4f | τ=%.4f s | %s', real(lambda), tau, mtype);
    end
    % 特征向量归一化输出
    vec = eigVec(:,i);
    vec_n = vec / max(abs(vec));
    fprintf('  归一化特征向量 [ΔV Δα Δq Δθ ΔH]: [');
    fprintf('%8.4f ', vec_n); fprintf(']\n\n');
end

fprintf('==================== 结论汇总 ====================\n');
for i = 1:n
    fprintf('%d. %s\n', i, report{i});
end
fprintf('====================================================\n\n');

%% ============== 2.1 开环阶跃响应（升降舵1°）—— 含高度 ==============
sys_ol_full = ss(A, B, eye(5), zeros(5,2));

t = 0:0.05:1000;
u_de = ones(size(t));
u_th = zeros(size(t));
u   = [u_de; u_th]';

y = lsim(sys_ol_full, u, t);
dV = y(:,1);  dAlpha = y(:,2);  dq = y(:,3);  dTheta = y(:,4);  dH = y(:,5);

figure('Name','开环纵向阶跃响应','NumberTitle','off');
subplot(511); plot(t, dV, 'b');     xlabel('t (s)'); ylabel('\Delta V (m/s)');   title('速度响应'); grid on;
subplot(512); plot(t, dAlpha, 'r'); xlabel('t (s)'); ylabel('\Delta \alpha (deg)'); title('迎角响应'); grid on;
subplot(513); plot(t, dq, 'g');     xlabel('t (s)'); ylabel('\Delta q (deg/s)');  title('俯仰角速率响应'); grid on;
subplot(514); plot(t, dTheta, 'm'); xlabel('t (s)'); ylabel('\Delta \theta (deg)'); title('俯仰角响应'); grid on;
subplot(515); plot(t, dH, 'k');     xlabel('t (s)'); ylabel('\Delta H (m)');      title('高度响应'); grid on;
sgtitle('开环纵向自然特性响应（升降舵单位阶跃）');

%% ============== 2.2 开环阶跃响应（油门单位阶跃）—— 含高度 ==============
u_de2 = zeros(size(t));
u_th2 = ones(size(t));        % 油门正向阶跃（若需反向请取负）
u2 = [u_de2; u_th2]';

y2 = lsim(sys_ol_full, u2, t);
dV2 = y2(:,1);  dAlpha2 = y2(:,2);  dq2 = y2(:,3);  dTheta2 = y2(:,4);  dH2 = y2(:,5);

figure('Name','开环纵向阶跃响应（油门，含高度）','NumberTitle','off');
subplot(511); plot(t, dV2, 'b-', 'LineWidth',1.2); xlabel('t (s)'); ylabel('\Delta V (m/s)');   title('速度响应'); grid on;
subplot(512); plot(t, dAlpha2, 'r-', 'LineWidth',1.2); xlabel('t (s)'); ylabel('\Delta \alpha (deg)'); title('迎角响应'); grid on;
subplot(513); plot(t, dq2, 'g-', 'LineWidth',1.2); xlabel('t (s)'); ylabel('\Delta q (deg/s)');  title('俯仰角速率响应'); grid on;
subplot(514); plot(t, dTheta2, 'm-', 'LineWidth',1.2); xlabel('t (s)'); ylabel('\Delta \theta (deg)'); title('俯仰角响应'); grid on;
subplot(515); plot(t, dH2, 'k-', 'LineWidth',1.2); xlabel('t (s)'); ylabel('\Delta H (m)');      title('高度响应'); grid on;
sgtitle('开环纵向自然特性响应（油门单位阶跃）');

%% ============== 3. 俯仰角控制系统设计（短周期简化） =============
A_sp = A([2 3 4],[2 3 4]);
B_sp = B([2 3 4],1);                % 升降舵输入

[num_q, den_q] = ss2tf(A_sp, B_sp, [0 1 0], 0);
G_q_de = tf(num_q, den_q);          % q/δe
[num_th, den_th] = ss2tf(A_sp, B_sp, [0 0 1], 0);
G_theta_de = tf(num_th, den_th);    % θ/δe

fprintf('===== 飞机本体 θ/δe 传递函数 =====\n');
tf(G_theta_de)

G_act = tf(10, [1 10]);            % 10/(s+10)

% ----- 3.1 内环设计（角速率反馈）-----
fprintf('===== 内环（俯仰角速率回路）设计 =====\n');
G_ol_inner = -G_q_de * G_act;      % 负反馈修正

figure; rlocus(G_ol_inner); sgrid(0.1:0.1:0.9, []);
title('俯仰角速率回路根轨迹（负反馈修正后）');
[Kq, ~] = rlocfind(G_ol_inner);
G_cl_inner = feedback(Kq * G_ol_inner, 1);
fprintf('>> 内环增益 Kq = %.4f\n\n', Kq);

% ----- 3.2 外环设计（俯仰角控制）-----
fprintf('===== 外环（俯仰角回路）设计 =====\n');
G_outer_plant = G_cl_inner * tf(1, [1 0]);   % 内环+积分

figure; rlocus(G_outer_plant); sgrid(0.1:0.1:0.9, []);
title('俯仰角控制回路根轨迹');
[Kth, ~] = rlocfind(G_outer_plant);
sys_pitch_cl = feedback(Kth * G_outer_plant, 1);
fprintf('>> 外环增益 Kθ = %.4f\n\n', Kth);

% ----- 3.3 俯仰角阶跃响应（指令 5°）-----
theta_cmd = 5;                     % 直接 5° 指令
t_sim = 0:0.01:10;
[y_step, t_step] = step(theta_cmd * sys_pitch_cl, t_sim);

figure; hold on;
plot(t_step, theta_cmd * ones(size(t_step)), 'k--', 'LineWidth', 1.2);
plot(t_step, y_step, 'b-', 'LineWidth', 1.5);
hold off;
grid on;
xlabel('时间 (s)');
ylabel('\Delta\theta (deg)');
title('俯仰角阶跃响应（指令 5°）');
legend('指令输入 \theta_{cmd} (deg)', '实际输出 \Delta\theta (deg)', 'Location','best');

%% ============== 4. 速度控制系统设计（长周期简化 + pidtune） =============
fprintf('==================== 速度控制系统设计（长周期简化，pidtune） ====================\n');

B_th = B(:, 2);                    

idx_fast = [2 3];   % α, q
idx_slow = [1 4];   % V, θ

A_ff = A(idx_fast, idx_fast);  A_fs = A(idx_fast, idx_slow);  B_f = B_th(idx_fast);
A_sf = A(idx_slow, idx_fast);  A_ss = A(idx_slow, idx_slow);  B_s = B_th(idx_slow);

A_red = A_ss - A_sf * (A_ff \ A_fs);
B_red = B_s  - A_sf * (A_ff \ B_f);
C_red = [1 0];                
D_red = 0;

sys_ph = ss(A_red, B_red, C_red, D_red);
G_V_dth_original = tf(sys_ph);                    
fprintf('原始传递函数 V/δt（静态增益 %.4f）：\n', dcgain(G_V_dth_original));
tf(G_V_dth_original)

G_act_th = tf(10, [1 10]);        
G_plant_corrected = -G_V_dth_original * G_act_th;   

wc_target = 0.0115;                 
[Gc_pi, info] = pidtune(G_plant_corrected, 'PI', wc_target);
Kp_val = Gc_pi.Kp;
Ki_val = Gc_pi.Ki;
fprintf('>> pidtune 自动整定的 PI 参数：Kp = %.4f, Ki = %.4f\n', Kp_val, Ki_val);

sys_vel_cl_pi = feedback(Gc_pi * G_plant_corrected, 1);

[~, zeta_cl, p_cl] = damp(sys_vel_cl_pi);
comp_cl = imag(p_cl) > 1e-4;
if any(comp_cl)
    [~, idx_cl] = max(real(p_cl(comp_cl)));
    zeta_speed = zeta_cl(comp_cl(idx_cl));
    wn_speed = abs(p_cl(comp_cl(idx_cl)));
    fprintf('速度控制系统闭环主导阻尼比 ζ = %.4f, 自然频率 ω_n = %.4f rad/s\n', zeta_speed, wn_speed);
else
    fprintf('速度控制系统闭环无振荡极点，等效阻尼比 >1\n');
    zeta_speed = 1.0;
end

vel_cmd = 10;                     
t_sim_v = 0:0.1:2000;              
[y_v, t_v] = step(vel_cmd * sys_vel_cl_pi, t_sim_v);

figure; hold on;
plot(t_v, vel_cmd * ones(size(t_v)), 'k--', 'LineWidth', 1.2);
plot(t_v, y_v, 'b-', 'LineWidth', 1.5);
hold off; grid on;
xlabel('时间 (s)'); ylabel('\Delta V (m/s)');
title('速度控制系统阶跃响应（指令 10 m/s，PI 控制，pidtune）');
legend('指令 V_{cmd}', '实际输出', 'Location','best');

fprintf('>> 最终采用的控制增益：Kp = %.4f, Ki = %.4f\n', Kp_val, Ki_val);

%% ============== 5.1 俯仰角控制系统闭环仿真（全状态方程） ==============
fprintf('===== 俯仰角控制系统全状态闭环仿真 =====\n');

A_full = A;
B_full = B(:,1);           

G_q_de_full = tf(ss(A, B(:,1), [0 0 1 0 0], 0));
G_theta_de_full = tf(ss(A, B(:,1), [0 0 0 1 0], 0));

G_act = tf(10, [1 10]);

if dcgain(G_q_de_full) < 0
    G_q_de_neg = -G_q_de_full;
else
    G_q_de_neg = G_q_de_full;
end
inner_full = feedback(Kq * G_act * G_q_de_neg, 1);   

G_outer_plant = inner_full * tf(1, [1 0]);   

[Gc_pi, info] = pidtune(G_outer_plant, 'PI', 0.5);
fprintf('外环PI控制器：Kp = %.4f, Ki = %.4f\n', Gc_pi.Kp, Gc_pi.Ki);

sys_pitch_full = feedback(Gc_pi * G_outer_plant, 1);

theta_cmd = 5;                     % 5° 指令
t_end = 500;   
[y_pitch_full, t_pitch] = step(theta_cmd * sys_pitch_full, t_end);

figure; hold on;
plot(t_pitch, theta_cmd * ones(size(t_pitch)), 'k--', 'LineWidth', 1.2);
plot(t_pitch, y_pitch_full, 'b-', 'LineWidth', 1.5);
hold off; grid on;
xlabel('时间 (s)'); ylabel('\Delta\theta (deg)');
title('俯仰角阶跃响应（全状态方程验证，外环加PI积分）');
legend('指令 (deg)', '全状态输出', 'Location','best');

%% ============== 5.2 速度控制系统闭环仿真（全状态方程） ==============
fprintf('===== 速度控制系统全状态闭环仿真 =====\n');

B_th = B(:,2);
G_V_dt_full = tf(ss(A, B_th, [1 0 0 0 0], 0));

if dcgain(G_V_dt_full) < 0
    G_V_dt_neg = -G_V_dt_full;
else
    G_V_dt_neg = G_V_dt_full;
end
G_act_th = tf(10, [1 10]);
G_plant_v_full = G_V_dt_neg * G_act_th;

% 直接使用 pidtune 得到的增益（而非硬编码）
Kp_v = Kp_val;       % 来自 pidtune
Ki_v = Ki_val;

Gc_pi_full = pid(Kp_v, Ki_v);

sys_vel_full = feedback(Gc_pi_full * G_plant_v_full, 1);

vel_cmd = 10;
t_sim_v = 0:0.1:2000;
[y_vel_full, t_vel] = step(vel_cmd * sys_vel_full, t_sim_v);

figure; hold on;
plot(t_vel, vel_cmd * ones(size(t_vel)), 'k--', 'LineWidth', 1.2);
plot(t_vel, y_vel_full, 'b-', 'LineWidth', 1.5);
hold off; grid on;
xlabel('时间 (s)'); ylabel('\Delta V (m/s)');
title('速度阶跃响应（全状态方程验证）');
legend('指令', '全状态输出', 'Location','best');

%% ============== 6. 高度控制系统设计（现代控制方法：LQR） ==============
fprintf('==================== 高度控制系统设计（LQR 状态反馈） ====================\n');

V0 = A(5,4);                     
fprintf('平衡速度 V0 = %.2f m/s\n', V0);

A_sp = A([2 3 4], [2 3 4]);
B_sp = B([2 3 4], 1);           

A_aug = [A_sp,                zeros(3,2);
         -V0,  0, V0, 0,     0;       
          0,   0,  0, -1,    0];      
B_aug = [B_sp; 0; 0];
C_aug = [0 0 0 1 0];
D_aug = 0;

sys_aug = ss(A_aug, B_aug, C_aug, D_aug);

Q = diag([0.1, 0.1, 0.1, 1, 10]);   
R = 1;                               
[K_lqr, S, CLP] = lqr(sys_aug, Q, R);
fprintf('>> LQR 反馈增益 K = [');
fprintf('%.4f ', K_lqr); fprintf(']\n');

sys_cl_lqr = ss(A_aug - B_aug*K_lqr, B_aug, C_aug, D_aug);
[wn_lqr, zeta_lqr, p_lqr] = damp(sys_cl_lqr);
fprintf('闭环主导极点阻尼比 ζ = %.4f, 自然频率 ω_n = %.4f rad/s\n', ...
        zeta_lqr(1), wn_lqr(1));

G_act = tf(10, [1 10]);

K_alpha = K_lqr(1);
K_q     = K_lqr(2);
K_theta = K_lqr(3);
K_h     = K_lqr(4);
K_i     = K_lqr(5);   

sys_full_states = ss(A_aug(1:4,1:4), B_aug(1:4), eye(4), zeros(4,1));
K_prop = [K_alpha, K_q, K_theta, K_h];
G_int = tf(K_i, [1 0]);

A_obj = A_aug(1:4,1:4); B_obj = B_aug(1:4);
C_obj_h = [0 0 0 1];   

A_cl = [A_obj,              B_obj*10,       zeros(4,1);   
        -K_prop,             -10,           -K_i;         
        -C_obj_h,            0,             0];           
B_cl = [zeros(4,1); 0; 1];   
C_cl = [C_obj_h, 0, 0];      
D_cl = 0;
sys_h_cl = ss(A_cl, B_cl, C_cl, D_cl);

h_cmd = 50;                     
t_h = 0:0.05:50;                
[y_h, t_h] = step(h_cmd * sys_h_cl, t_h);

figure; hold on;
plot(t_h, h_cmd * ones(size(t_h)), 'k--', 'LineWidth', 1.2);
plot(t_h, y_h, 'b-', 'LineWidth', 1.5);
hold off; grid on;
xlabel('时间 (s)'); ylabel('\Delta H (m)');
title('高度控制系统阶跃响应（LQR 状态反馈，指令 50 m）');
legend('指令 H_c', '实际输出', 'Location','best');

%% ============== 俯仰角/迎角 LQR 状态反馈设计 ==============
fprintf('===== 俯仰角/迎角 LQR 状态反馈控制 =====\n');

A_sp = A([2 3 4], [2 3 4]);
B_sp = B([2 3 4], 1);         

A_aug = [A_sp,               zeros(3,1);
         0, 0, -1,           0];          
B_aug = [B_sp; 0];

Q = diag([10, 1, 50, 100]);   
R = 1;                         

[K_lqr, S, CLP] = lqr(A_aug, B_aug, Q, R);
K_alpha = K_lqr(1);
K_q     = K_lqr(2);
K_theta = K_lqr(3);
K_int   = K_lqr(4);

fprintf('>> LQR 反馈增益:\n');
fprintf('   K_α  = %.4f\n', K_alpha);
fprintf('   K_q  = %.4f\n', K_q);
fprintf('   K_θ  = %.4f\n', K_theta);
fprintf('   K_i  = %.4f\n\n', K_int);

A_obj = A_sp;
B_obj = B_sp;

A_cl = [A_obj,              B_obj*10,        zeros(3,1);  
        -K_alpha, -K_q, -K_theta, -10,       -K_int;     
        0,  0, -1,          0,               0];         
B_cl = [zeros(4,1); 1];              
C_cl = [0 0 1 0 0];                  
D_cl = 0;
sys_theta_cl_lqr = ss(A_cl, B_cl, C_cl, D_cl);

p_theta = pole(sys_theta_cl_lqr);
fprintf('闭环极点:\n');
disp(p_theta);
if any(real(p_theta) > 0)
    warning('存在不稳定极点，请调整 Q, R 权重！');
end

theta_cmd = 5;                     % 5° 指令
t_sim = 0:0.01:15;
[y_theta, t_theta] = step(theta_cmd * sys_theta_cl_lqr, t_sim);

figure; hold on;
plot(t_theta, theta_cmd * ones(size(t_theta)), 'k--', 'LineWidth', 1.2);
plot(t_theta, y_theta, 'b-', 'LineWidth', 1.5);
hold off; grid on;
xlabel('时间 (s)'); ylabel('\Delta\theta (deg)');
title('俯仰角阶跃响应（LQR 状态反馈，带积分）');
legend('指令 \theta_c (deg)', '实际输出');

C_full = [1 0 0 0 0; 0 1 0 0 0; 0 0 1 0 0; 0 0 0 1 0; 0 0 0 0 1];
sys_all = ss(A_cl, B_cl, C_full, zeros(5,1));
[y_all, t_all] = step(theta_cmd * sys_all, t_sim);

figure;
subplot(311);
plot(t_all, y_all(:,1)); ylabel('\alpha (deg)'); title('迎角响应'); grid on;
subplot(312);
plot(t_all, y_all(:,2)); ylabel('q (deg/s)'); title('俯仰角速率响应'); grid on;
subplot(313);
plot(t_all, y_all(:,3)); ylabel('\theta (deg)'); title('俯仰角响应'); grid on;
xlabel('时间 (s)');