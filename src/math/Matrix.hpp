// 行列累乗 (ll / mm 等に対応): 積 O(N^3), 累乗 O(N^3 log K)
template<class T> struct Matrix {
   int h, w;
   V<V<T>> a;
   Matrix(int h_, int w_, T v = 0) : h(h_), w(w_), a(h_, V<T>(w_, v)) {}
   static Matrix eye(int n) {
      Matrix I(n, n);
      rep(i, 0, n) I[i][i] = 1;
      return I;
   }
   V<T>& operator[](int i) { return a[i]; }
   const V<T>& operator[](int i) const { return a[i]; }
   Matrix operator*(const Matrix& b) const {
      Matrix c(h, b.w);
      rep(i, 0, h) rep(k, 0, w) rep(j, 0, b.w) c[i][j] += a[i][k] * b[k][j];
      return c;
   }
   Matrix pow(ll n) const {
      Matrix x = *this, r = eye(h);
      for(; n > 0; n >>= 1, x = x * x)
         if(n & 1) r = r * x;
      return r;
   }
};
