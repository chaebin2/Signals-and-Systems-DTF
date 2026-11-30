
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdint.h>
#include <math.h>

#define FS 8000.0
#define PI 3.14159265358979323846
#define MAX_N 2000

// N개 샘플을 DFT하여 주파수 스펙트럼 계산
int analyze(const int8_t samples[], int N)
{
    char sample1[40];
    sprintf(sample1, "spectrum_%d.csv", N);

    FILE* out = fopen(sample1, "w");

    if (out == NULL) {
        printf("CSV 파일 생성 실패\n");
        return 0;
    }

    fprintf(out, "frequency_hz,magnitude\n");

    int peak_k = 0;
    double peak_mag = -1.0;

    // DFT: 양의 주파수 구간 계산
    for (int k = 0; k <= N / 2; k++) {
        double real = 0.0;
        double imag = 0.0;

        for (int n = 0; n < N; n++) {
            double angle = 2.0 * PI * k * n / N;

            real += samples[n] * cos(angle);
            imag -= samples[n] * sin(angle);
        }

        double magnitude = sqrt(real * real + imag * imag);
        double frequency = k * FS / N;

        fprintf(out, "%.6f,%.9f\n", frequency, magnitude);

        if (magnitude > peak_mag) {
            peak_mag = magnitude;
            peak_k = k;
        }
    }

    fclose(out);

    printf("N = %d\n", N);
    printf("Peak index = %d\n", peak_k);
    printf("Peak frequency = %.2f Hz\n", peak_k * FS / N);
    printf("Peak magnitude = %.3f\n\n", peak_mag);

    return 1;
}

int main(void)
{
    FILE* in = fopen("sample1.snd", "rb");

    if (in == NULL) {
        printf("sample1.snd 파일을 열 수 없습니다.\n");
        return 1;
    }

    int8_t samples[MAX_N];

    size_t count = fread(samples, sizeof(int8_t), MAX_N, in);
    fclose(in);

    if (count < MAX_N) {
        printf("샘플 개수가 부족합니다.\n");
        return 1;
    }

    int sizes[] = { 500, 1000, 2000 };

    for (int i = 0; i < 3; i++) {
        if (!analyze(samples, sizes[i])) {
            return 1;
        }
    }

    return 0;
}
