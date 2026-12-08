// 偏角ソート (整数座標・誤差なし, [0, 2π), 原点は先頭)
struct PointL {
   ll x, y;
   PointL operator+(PointL p) const { return {x + p.x, y + p.y}; }
   PointL operator-(PointL p) const { return {x - p.x, y - p.y}; }
};
ll crossL(PointL a, PointL b) { return a.x * b.y - a.y * b.x; }
int halfL(PointL p) { return (p.x == 0 && p.y == 0) ? 0 : (p.y < 0 || (p.y == 0 && p.x < 0)) ? 2 : 1; }
void argumentSort(V<PointL>& ps) {
   sort(ps.begin(), ps.end(), [](PointL a, PointL b) {
      return halfL(a) != halfL(b) ? halfL(a) < halfL(b) : crossL(a, b) > 0;
   });
}
