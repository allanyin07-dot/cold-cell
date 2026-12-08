s7_params                          % load C, Rth, Tamb, Tset, Pmax
Cs   = [22.5 45 67.5];             % C at 50%, 100%, 150%
Rths = [7.5 15 22.5];              % Rth at 50%, 100%, 150%
res  = [];
figure; hold on; grid on

for C = Cs
    for Rth = Rths
        out = sim("s7_heater_loop");
        T   = out.T_log;
        os  = max(T.Data) - Tset;              % overshoot
        k   = find(T.Data >= Tset - 0.1, 1);   % first time within 0.1 of 8
        if isempty(k), tr = NaN; else, tr = T.Time(k)/60; end
        res = [res; C, Rth, C*Rth, Tset - Tamb, (Tset-Tamb)/Rth, ...
            ~isnan(tr), os, tr, T.Data(end)];
        plot(T.Time, T.Data, "DisplayName", sprintf("C=%g, Rth=%g", C, Rth))
    end
end

yline(Tset, "--", "Target 8 °C", "HandleVisibility", "off")
xlabel("Time (s)"); ylabel("Cell temperature (°C)")
title("S7 sweep: P = 1, I = 0.005, clamping")
legend("Location", "southeast")

R = array2table(res(:,[1 2 3 5 6 7 8 9]), "VariableNames", ...
    ["C","Rth","tau_s","P_hold_W","Reaches8","Overshoot_C","t_reach_min","Final_C"])
exportgraphics(gcf, "s7_sweep.png", "Resolution", 200)