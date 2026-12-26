/* Exact counts of abelian-square-free words over a 4-letter alphabet,
   and of maximal / extremal ones, by length. DFS, first letter fixed to 0
   by alphabet-permutation symmetry; printed counts multiplied by 4.
   Maximal: no letter extends on left or right. Extremal: inserting any
   letter at any position creates an abelian square. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
int MAXL; long long cnt[64], maxi[64], extr[64];
char w[64]; char ex_max[64] = "", ex_ext[64] = "";
int bad_end(const char *a, int pos) {
  for (int L = 1; 2*L <= pos+1; L++) { int c[4] = {0};
    for (int i = 0; i < L; i++) { c[(int)a[pos-2*L+1+i]]++; c[(int)a[pos-L+1+i]]--; }
    if (!c[0] && !c[1] && !c[2] && !c[3]) return 1; }
  return 0;
}
int has_square(const char *a, int len) {
  for (int s = 0; s < len; s++) for (int L = 1; s+2*L <= len; L++) { int c[4] = {0};
    for (int i = 0; i < L; i++) { c[(int)a[s+i]]++; c[(int)a[s+L+i]]--; }
    if (!c[0] && !c[1] && !c[2] && !c[3]) return 1; }
  return 0;
}
void record(char *dst, int len) {
  if (dst[0]) return;
  for (int i = 0; i < len; i++) dst[i] = '1' + w[i];
  dst[len] = 0;
}
void dfs(int len) {
  cnt[len]++;
  int canR = 0, canL = 0; char tmp[65];
  for (int ch = 0; ch < 4; ch++) {
    w[len] = ch; if (!bad_end(w, len)) canR = 1;
    tmp[0] = ch; memcpy(tmp+1, w, len); if (!has_square(tmp, len+1)) canL = 1;
  }
  if (!canR && !canL) { maxi[len]++; if (len == 11) record(ex_max, len); }
  int canIns = 0;
  for (int pos = 0; pos <= len && !canIns; pos++)
    for (int ch = 0; ch < 4; ch++) {
      memcpy(tmp, w, pos); tmp[pos] = ch; memcpy(tmp+pos+1, w+pos, len-pos);
      if (!has_square(tmp, len+1)) { canIns = 1; break; }
    }
  if (!canIns) { extr[len]++; if (len == 12) record(ex_ext, len); }
  if (len == MAXL) return;
  for (int ch = 0; ch < 4; ch++) { w[len] = ch; if (!bad_end(w, len)) dfs(len+1); }
}
int main(int argc, char **argv) {
  MAXL = argc > 1 ? atoi(argv[1]) : 20;
  w[0] = 0; dfs(1);
  printf("length count maximal extremal\n");
  for (int l = 1; l <= MAXL; l++)
    printf("%d %lld %lld %lld\n", l, cnt[l]*4, maxi[l]*4, extr[l]*4);
  printf("example maximal length 11: %s\n", ex_max);
  printf("example extremal length 12: %s\n", ex_ext);
  return 0;
}
