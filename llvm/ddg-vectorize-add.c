void add(float *restrict a, const float *restrict b, const float *restrict c, int n) {
  for (int i = 0; i < n; i++)   a[i] = b[i] + c[i];      // independent iterations
}

