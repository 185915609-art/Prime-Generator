#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#define N 2005
FILE* fw;
struct MyInt {
    short len, bit[N];
};
struct MyInt val, Lft;
struct MyInt Zero, Bit, Base; //0,1,2
struct MyInt Pw[N]; //2^i
struct MyInt a;//Goal
int lft, n;
int bit[N<<3], len_bit; //Binary
int prime[N] = {1, 2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 87, 89, 93, 97};
int max (int x, int y) { if (x < y) return y; return x; }
struct MyInt Myi (int x) {
    struct MyInt Ans; Ans.len = 0;
    for (int i=0; i<N; ++i) Ans.bit[i] = 0;
    while (x) Ans.bit[Ans.len++] = x % 10, x /= 10;
    if (!Ans.len) Ans.len = 1;
    return Ans;
}
int icheck (int x) {
    for (int i=2; i*i<=x; ++i) if (x % i == 0) return 0;
    return 1;
}
int Same (struct MyInt x, struct MyInt y) {
    if (x.len != y.len) return 0;
    for (int i=0; i<x.len; ++i) if (x.bit[i] != y.bit[i]) return 0;
    return 1;
}
int cmp (struct MyInt x, struct MyInt y) {
    if (x.len < y.len) return 1;
    if (x.len > y.len) return 0;
    for (int i=x.len-1; i>=0; --i) {
        if (x.bit[i] < y.bit[i]) return 1;
        if (x.bit[i] > y.bit[i]) return 0;
    }
    return 0;
}
struct MyInt Ngt (struct MyInt x) {
    for (int i=0; i<x.len; ++i) x.bit[i] = -x.bit[i];
    return x;
}
struct MyInt Add (struct MyInt x, struct MyInt y) {
    int L = max (x.len, y.len) + 1;
    for (int i=0; i<y.len; ++i) x.bit[i] += y.bit[i];
    for (int i=0; i<L; ++i) {
        x.bit[i+1] += x.bit[i] / 10; x.bit[i] %= 10;
        if (x.bit[i]) x.len = i+1;
    }
    return x;
}
struct MyInt Mns (struct MyInt x, struct MyInt y) {
    for (int i=0; i<x.len; ++i) {
        x.bit[i] -= y.bit[i];
        if (x.bit[i] < 0) {
            --x.bit[i+1];
            x.bit[i] += 10;
        }
    }
    while (x.len && !x.bit[x.len-1]) --x.len;
    return x;
}
struct MyInt Time (struct MyInt x, struct MyInt y) {
    struct MyInt Ans; Ans.len = 0;
    for (int i=0; i<N; ++i) Ans.bit[i] = 0;
    if (!x.len || !y.len) return Ans;
    for (int i=0; i<x.len; ++i)
        for (int j=0; j<y.len; ++j) Ans.bit[i+j] += x.bit[i] * y.bit[j];
    for (int i=0; i<x.len+y.len; ++i) {
        Ans.bit[i+1] += Ans.bit[i] / 10;
        Ans.bit[i] %= 10;
        if (Ans.bit[i]) Ans.len = i+1;
    }
    return Ans;
}
struct MyInt iDivide (struct MyInt x, int y) {
    struct MyInt Ans; int len = x.len, now = 0;
    for (int i=0; i<len; ++i) Ans.bit[i] = 0;
    for (int i=len-1; i>=0; --i) {
        now = now * 10 + x.bit[i];
        if (now >= y) {
            Ans.bit[i] = now / y;
            now %= y;
        }
    } lft = now; Ans.len = len;
    while (!Ans.bit[Ans.len-1]) --Ans.len;
    return Ans;
}
struct MyInt Divide (struct MyInt x, struct MyInt y) {
    struct MyInt l = Zero, r = x;
    while (cmp (Add (l, Bit), r)) {
        struct MyInt mid = iDivide (Add (l, r), 2);
        if (cmp (Time (y, mid), x)) l = mid;
        else r = mid;
    }
    Lft = Mns (x, Time (y, l));
    if (cmp (x, Time (y, r))) return l;
    Lft = Mns (x, Time (y, r));
    return r;
}
int iMod (struct MyInt x, int y) { iDivide (x, y); return lft; }
struct MyInt Mod (struct MyInt x, struct MyInt y) { Divide (x, y); return Lft; }
struct MyInt Pow (struct MyInt a, struct MyInt x, struct MyInt mod) {
    if (!cmp (a, mod)) a = Mod (a, mod);
    len_bit = 0;
    while (cmp (Bit, x)) {
        bit[++len_bit] = x.bit[0] & 1;
        x = iDivide (x, 2);
    }
    bit[++len_bit] = 1;
    struct MyInt Ans;
    if (bit[len_bit]) Ans = a;
    else Ans = Bit;
    for (int i=len_bit-1; i>=1; --i) {
        Ans = Mod (Time (Ans, Ans), mod);
        if (bit[i]) Ans = Mod (Time (Ans, a), mod);
    }
    return Ans;
}
int check (struct MyInt x) {
    if (x.bit[0] == 5 || (x.bit[0] % 2 == 0)) return 0;
    for (int i=1; i<=25; ++i) {
        iDivide (x, prime[i]);
        if (!lft) return 0;
    }
    int k = 0;
    struct MyInt q = Mns (x, Bit), t;
    for (; q.bit[0] % 2 == 0; ++k) q = iDivide (q, 2);
    t.len = x.len-1;
    for (int i=1; i<=10; ++i) {
        for (int j=t.len-1; j>=0; --j) t.bit[j] = rand () % 9 + 1;
        struct MyInt pw = Pow (t, q, x);
        if (pw.len == 1 && pw.bit[0] == 1) continue ;
        int flag = 1;
        for (int j=0; j<k; ++j)
            if (Same (Mns (x, Bit), Pow (t, Time (Pw[j], q), x))) {
                flag = 0;
                break ;
            }
        if (flag) return 0;
    }
    return 1;
}
void Gen () {
    a.len = n;
    a.bit[a.len-1] = rand () % 9 + 1;
    for (int i=a.len-2; i>=0; --i)
        a.bit[i] = rand () % 10;
    return ;
}
void Output (struct MyInt x) {
    if (!x.len) fprintf (fw, "0");
    len_bit = 0;
    while (cmp (Bit, x)) {
        bit[++len_bit] = x.bit[0] & 1;
        x = iDivide (x, 2);
    }
    bit[++len_bit] = 1;
    int sum = 0;
    for (int i=len_bit; i>(len_bit/4)*4; --i) sum = sum * 2 + bit[i];
    if (sum) fprintf (fw, "%x", sum);
    for (int i=(len_bit/4)*4; i>=1; i-=4) {
        sum = 0;
        for (int j=i; j>=i-3; --j) sum = sum * 2 + bit[j];
        fprintf (fw, "%x", sum);
    }
    return ;
}
int main () {
    int Tm = time (0);
    fw = fopen ("prime.txt", "w");
    srand ((unsigned) time (NULL));
    Bit.len = Bit.bit[0] = 1; Zero.len = 1;
    Base.len = 1; Base.bit[0] = 2; Pw[0] = Bit;
    for (int i=1; i<N; ++i) Pw[i] = Time (Pw[i-1], Base);
    printf ("输入生成长度（十进制）:"); scanf ("%d", &n);
    fprintf (fw, "Random Test\n");
    for (int i=1; i<=10; ++i) {
        Gen (); Output (a);
        fprintf (fw, " %d\n", check (a));
    }
    fprintf (fw, "Prime Generate\n");
    while (!check (a)) Gen ();
    Output (a); fprintf (fw, "\n");
    fprintf (fw, "Time cost:%ld\n", time (0) - Tm);
    fclose (fw);
    return 0;
}