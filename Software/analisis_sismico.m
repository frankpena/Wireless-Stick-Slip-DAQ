% =========================================================================
% SCRIPT DE ANÁLISIS Y METROLOGÍA: MODELO DE FRICCIÓN STICK-SLIP
% =========================================================================

% Cargar los datos del archivo CSV
filename = 'experimento_2026-06-18_13-01-20.csv';
data = readtable(filename);

% Extraer y procesar variables
% Convertimos el tiempo (que está en texto HH:MM:SS.SSS) a segundos relativos
tiempo_str = string(data.TiempoPC);
tiempo_datetime = datetime(tiempo_str, 'InputFormat', 'HH:mm:ss.SSS');
tiempo_seg = seconds(tiempo_datetime - tiempo_datetime(1)); % Tiempo desde 0s

% Vectores de datos puros
ax = data.AccX_mss;
ay = data.AccY_mss;
az = data.AccZ_mss;
fuerza = data.Peso_kg;

% Procesamiento de Señales
% Para visualización, aplicamos el offset que mencionaste a Ax
ax_plot = ax + 0.2; 

% La aceleración en Z tiene la gravedad de la Tierra incluida (~1.0 g). 
% Se la restamos para aislar solo las vibraciones puras del "sismo".
az_fluctuacion = az - mean(az); 

% Asumimos que los primeros 2 segundos el motor estaba apagado (Sistema en reposo)
% Si en tu experimento el motor arrancó de inmediato, cambia este '2' por 
% un segmento de tiempo donde sepas que estuvo totalmente quieto.
idx_reposo = find(tiempo_seg < 2.0); 

if length(idx_reposo) > 10
    ruido_fuerza = std(fuerza(idx_reposo));
    ruido_ax = std(ax(idx_reposo));
    ruido_ay = std(ay(idx_reposo));
    ruido_az = std(az_fluctuacion(idx_reposo));
else
    % Fallback por si no hay datos de reposo suficientes
    ruido_fuerza = 0; ruido_ax = 0; ruido_ay = 0; ruido_az = 0;
end

% Un sismo ocurre cuando hay un pico violento de vibración en Z.
% Umbral dinámico: Solo detecta vibraciones que superen 5 veces el ruido base (5-sigma)
umbral_deteccion = max(0.05, 5 * ruido_az); 

[picos_z, indices_sismos] = findpeaks(abs(az_fluctuacion), ...
    'MinPeakProminence', umbral_deteccion, ... 
    'MinPeakDistance', 20); % Distancia mínima entre sismos (muestras)

fig = figure('Name', 'Análisis Sismológico Stick-Slip', 'Position', [100, 100, 1000, 600]);

% Graficar señales
plot(tiempo_seg, fuerza, 'b', 'LineWidth', 1.5, 'DisplayName', 'Tensión (Fuerza)'); hold on;
plot(tiempo_seg, az, 'Color', [0.5 0 0.5], 'LineWidth', 1.2, 'DisplayName', 'Acel. Z (Vertical)');
plot(tiempo_seg, ay, 'Color', [0.93 0.69 0.13], 'LineWidth', 1.2, 'DisplayName', 'Acel. Y (Avance)');
plot(tiempo_seg, ax_plot, 'Color', [0.85 0.33 0.1], 'LineWidth', 1.2, 'DisplayName', 'Acel. X (+0.2 Offset)');

% Marcar los Sismos detectados automáticamente
if ~isempty(indices_sismos)
    plot(tiempo_seg(indices_sismos), fuerza(indices_sismos), 'ro', ...
        'MarkerSize', 8, 'LineWidth', 2, 'DisplayName', 'Sismo Detectado');
end

% Estética de la gráfica
title('Dinámica de Fricción Stick-Slip (Modelo Burridge-Knopoff)', 'FontSize', 14);
xlabel('Tiempo (segundos)', 'FontSize', 12);
ylabel('Magnitud (kg / m/s^2)', 'FontSize', 12);
legend('Location', 'best');
grid on;
set(gca, 'FontSize', 11);

clc;
disp('================================================================');
disp('      REPORTE SISMOLÓGICO Y ANÁLISIS DE ERROR DEL EXPERIMENTO');
disp('================================================================');
fprintf('Archivo analizado: %s\n\n', filename);

disp('--- 1. CARACTERIZACIÓN DEL RUIDO BASE (INCERTIDUMBRE TIPO A) ---');
fprintf('Ventana de reposo evaluada: %.1f segundos (%d muestras)\n', tiempo_seg(idx_reposo(end)), length(idx_reposo));
fprintf('Ruido RMS Fuerza (HX711): ± %.4f kg\n', ruido_fuerza);
fprintf('Ruido RMS Acel. Z (MPU) : ± %.4f m/s^2\n', ruido_az);
fprintf('Límite de detección seguro (3-Sigma): %.4f kg\n\n', 3 * ruido_fuerza);

disp('--- 2. ANÁLISIS DE LOS EVENTOS SÍSMICOS (STICK-SLIP) ---');
fprintf('Total de eventos detectados: %d\n', length(indices_sismos));

if ~isempty(indices_sismos)
    % Calcular la magnitud de caída de tensión (Drop) y SNR
    caidas_tension = zeros(length(indices_sismos), 1);
    snr_z = zeros(length(indices_sismos), 1);
    
    for i = 1:length(indices_sismos)
        % Buscar el mínimo de tensión justo después del sismo (ventana de 25 muestras)
        ventana = min(indices_sismos(i)+25, length(fuerza));
        fuerza_minima = min(fuerza(indices_sismos(i):ventana));
        caidas_tension(i) = fuerza(indices_sismos(i)) - fuerza_minima;
        
        % SNR = Pico de Aceleración / Ruido Base de Aceleración
        snr_z(i) = picos_z(i) / ruido_az;
    end
    
    % Error Estadístico de la Dinámica
    media_drop = mean(caidas_tension);
    std_drop = std(caidas_tension);
    
    fprintf('Caída de Tensión (Drop): %.3f kg  [± %.3f kg (1σ)]\n', media_drop, std_drop);
    fprintf('Relación Señal-Ruido (SNR) Promedio: %.1f (Excelente si > 10)\n', mean(snr_z));
end
disp('================================================================');
