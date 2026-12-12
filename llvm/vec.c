void add(float *restrict a, const float *restrict b, const float *restrict c, int n) {
  for (int i = 0; i < n; i++)
    a[i] = b[i] + c[i];
}
void prefix(float *restrict a, const float *restrict b, int n) {
  for (int i = 1; i < n; i++)
    a[i] = a[i-1] + b[i];
}
void dist4(float *restrict a, const float *restrict b, int n) {
  for (int i = 4; i < n; i++)
    a[i] = a[i-4] + b[i];
}
