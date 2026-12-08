// 中国剰余定理 (ACL 互換, 要 ExtGCD.hpp, オーバーフロー対策済)
// x ≡ r[i] (mod m[i]) の解 {rem, lcm}。解なしなら {0, 0}
pair<ll, ll> crt(const V<ll>& r, const V<ll>& m) {
   ll r0 = 0, m0 = 1;
   rep(i, 0, sz(r)) {
      ll r1 = (r[i] % m[i] + m[i]) % m[i], m1 = m[i];
      ll p, q, g = extgcd(m0, m1, p, q);
      if((r1 - r0) % g != 0) return {0, 0};
      ll u1 = m1 / g;
      ll x = (__int128)((r1 - r0) / g % u1 + u1) * (p % u1 + u1) % u1;
      r0 += x * m0, m0 *= u1;
   }
   return {r0, m0};
}
