template<class T> struct Compress {
   V<T> xs;
   Compress() = default;
   Compress(const V<T>& a) : xs(a) { build(); }
   void add(T x) { xs.push_back(x); }
   void build() {
      sort(xs.begin(), xs.end());
      xs.erase(unique(xs.begin(), xs.end()), xs.end());
   }
   int get(T x) const { return lower_bound(xs.begin(), xs.end(), x) - xs.begin(); }
   T inv(int i) const { return xs[i]; }
   int size() const { return sz(xs); }
};
