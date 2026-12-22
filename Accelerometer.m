//This is a matlab file for graphing the data

// %% Load Data
// opts = detectImportOptions('imu_data_0.csv', 'Delimiter', ',');
// opts.VariableNamesLine = 1;
// opts.DataLines = [2 Inf];

// data = readtable('imu_data_0.csv', opts);

// %% Extract Time
// time = data.Time_us / 1e6;

// % Calculate sampling frequency
// Fs = 1 / mean(diff(time));

// fprintf('Sampling Frequency: %.2f Hz\n', Fs);

// %% Extract Accelerometer Data

// % MPU6050 #1
// AccX1 = data.AccX1_g;
// AccY1 = data.AccY1_g;
// AccZ1 = data.AccZ1_g;

// % MPU6050 #2
// AccX2 = data.AccX2_g;
// AccY2 = data.AccY2_g;
// AccZ2 = data.AccZ2_g;

// %% Extract Gyroscope Data

// % MPU6050 #1
// GyroX1 = data.GyroX1_dps;
// GyroY1 = data.GyroY1_dps;
// GyroZ1 = data.GyroZ1_dps;

// % MPU6050 #2
// GyroX2 = data.GyroX2_dps;
// GyroY2 = data.GyroY2_dps;
// GyroZ2 = data.GyroZ2_dps;

// %% Calculate FFT

// % Number of samples
// N = length(time);
// NFFT = 2^nextpow2(N);

// % Frequency axis
// f_plot = (0:NFFT/2) * Fs / NFFT;

// % Accelerometer FFTs
// X1_fft = fft(AccX1, NFFT);
// Y1_fft = fft(AccY1, NFFT);
// Z1_fft = fft(AccZ1, NFFT);

// X2_fft = fft(AccX2, NFFT);
// Y2_fft = fft(AccY2, NFFT);
// Z2_fft = fft(AccZ2, NFFT);

// % Positive-frequency magnitudes
// X1_mag = abs(X1_fft(1:NFFT/2+1));
// Y1_mag = abs(Y1_fft(1:NFFT/2+1));
// Z1_mag = abs(Z1_fft(1:NFFT/2+1));

// X2_mag = abs(X2_fft(1:NFFT/2+1));
// Y2_mag = abs(Y2_fft(1:NFFT/2+1));
// Z2_mag = abs(Z2_fft(1:NFFT/2+1));

// %% MPU6050 #1 - Accelerometer Plots

// figure;
// subplot(2,1,1)
// plot(time, AccX1)
// title('MPU1 X Acceleration')
// xlabel('Time (s)')
// ylabel('Acceleration (g)')
// grid on

// subplot(2,1,2)
// plot(f_plot, X1_mag)
// title('MPU1 X Acceleration Spectrum')
// xlabel('Frequency (Hz)')
// ylabel('Magnitude')
// xlim([0 Fs/2])
// grid on

// figure;
// subplot(2,1,1)
// plot(time, AccY1)
// title('MPU1 Y Acceleration')
// xlabel('Time (s)')
// ylabel('Acceleration (g)')
// grid on

// subplot(2,1,2)
// plot(f_plot, Y1_mag)
// title('MPU1 Y Acceleration Spectrum')
// xlabel('Frequency (Hz)')
// ylabel('Magnitude')
// xlim([0 Fs/2])
// grid on

// figure;
// subplot(2,1,1)
// plot(time, AccZ1)
// title('MPU1 Z Acceleration')
// xlabel('Time (s)')
// ylabel('Acceleration (g)')
// grid on

// subplot(2,1,2)
// plot(f_plot, Z1_mag)
// title('MPU1 Z Acceleration Spectrum')
// xlabel('Frequency (Hz)')
// ylabel('Magnitude')
// xlim([0 Fs/2])
// grid on

// %% MPU6050 #2 - Accelerometer Plots

// figure;
// subplot(2,1,1)
// plot(time, AccX2)
// title('MPU2 X Acceleration')
// xlabel('Time (s)')
// ylabel('Acceleration (g)')
// grid on

// subplot(2,1,2)
// plot(f_plot, X2_mag)
// title('MPU2 X Acceleration Spectrum')
// xlabel('Frequency (Hz)')
// ylabel('Magnitude')
// xlim([0 Fs/2])
// grid on

// figure;
// subplot(2,1,1)
// plot(time, AccY2)
// title('MPU2 Y Acceleration')
// xlabel('Time (s)')
// ylabel('Acceleration (g)')
// grid on

// subplot(2,1,2)
// plot(f_plot, Y2_mag)
// title('MPU2 Y Acceleration Spectrum')
// xlabel('Frequency (Hz)')
// ylabel('Magnitude')
// xlim([0 Fs/2])
// grid on

// figure;
// subplot(2,1,1)
// plot(time, AccZ2)
// title('MPU2 Z Acceleration')
// xlabel('Time (s)')
// ylabel('Acceleration (g)')
// grid on

// subplot(2,1,2)
// plot(f_plot, Z2_mag)
// title('MPU2 Z Acceleration Spectrum')
// xlabel('Frequency (Hz)')
// ylabel('Magnitude')
// xlim([0 Fs/2])
// grid on

// %% Compare MPU6050 #1 and #2

// % X-axis comparison
// figure;
// plot(time, AccX1, 'r')
// hold on
// plot(time, AccX2, 'b')
// grid on
// legend('MPU1 X','MPU2 X')
// xlabel('Time (s)')
// ylabel('Acceleration (g)')
// title('X-Axis Accelerometer Comparison')

// % Y-axis comparison
// figure;
// plot(time, AccY1, 'r')
// hold on
// plot(time, AccY2, 'b')
// grid on
// legend('MPU1 Y','MPU2 Y')
// xlabel('Time (s)')
// ylabel('Acceleration (g)')
// title('Y-Axis Accelerometer Comparison')

// % Z-axis comparison
// figure;
// plot(time, AccZ1, 'r')
// hold on
// plot(time, AccZ2, 'b')
// grid on
// legend('MPU1 Z','MPU2 Z')
// xlabel('Time (s)')
// ylabel('Acceleration (g)')
// title('Z-Axis Accelerometer Comparison')

// %% Gyroscope Comparison

// figure;
// subplot(3,1,1)
// plot(time, GyroX1, 'r')
// hold on
// plot(time, GyroX2, 'b')
// title('Gyroscope X-Axis Comparison')
// ylabel('Angular Velocity (deg/s)')
// legend('MPU1','MPU2')
// grid on

// subplot(3,1,2)
// plot(time, GyroY1, 'r')
// hold on
// plot(time, GyroY2, 'b')
// title('Gyroscope Y-Axis Comparison')
// ylabel('Angular Velocity (deg/s)')
// legend('MPU1','MPU2')
// grid on

// subplot(3,1,3)
// plot(time, GyroZ1, 'r')
// hold on
// plot(time, GyroZ2, 'b')
// title('Gyroscope Z-Axis Comparison')
// xlabel('Time (s)')
// ylabel('Angular Velocity (deg/s)')
// legend('MPU1','MPU2')
// grid on