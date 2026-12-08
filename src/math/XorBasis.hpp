// XOR 基底 (降順保持: 最大 XOR・線形独立判定)
struct XorBasis {
   V<ll> b;
   bool add(ll x) {
      each(v, b) x = min(x, x ^ v);
      if(!x) return false;
      b.push_back(x);
      sort(b.rbegin(), b.rend());
      return true;
   }
   ll max_xor(ll x = 0) const {
      each(v, b) x = max(x, x ^ v);
      return x;
   }
};
