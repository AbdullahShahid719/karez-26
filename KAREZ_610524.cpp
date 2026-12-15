// KAREZ-26 : Water project (Parts 0 to 6)
// Author: Abdullah Shahid, CMS ID 610524
#include <iostream>
#include <iomanip>
using namespace std;

const int MOD = 1000000007;
const int WMOD = 1000003;
const int MAXN = 20;   // most mohallas
const int MAXM = 16;   // most tanker requests
const int MAXG = 30;   // largest map side
const int MAXP = 8;    // most reservoirs
const int MAXW = 32;   // most words in a line
const int WL = 102;    // longest word
const char NAME_TEXT[] = "Abdullah Shahid";
const char CMS_TEXT[] = "610524";
const char DIRS[8][5] = {"NESW", "ESWN", "SWNE", "WNES", "NWSE", "WSEN", "SENW", "ENWS"};
const int LO[5] = {0, 50, 200, 300, 5};
const int HI[5] = {0, 400, 1500, 6000, 60};
const int RATE[5] = {0, 120, 20, 75, 3000};
const char TLET[6] = "?HSRF";
const char PNAME[13][4] = {"N", "PCT", "VAR", "M", "Q", "R", "C", "SM", "DIR", "KW", "KB", "NR", "K"};
const char CMDS[15][10] = {"ID", "PARAMS", "PEOPLE", "SHARE", "TANKER", "MAP", "PIPES",
                           "REPORT", "FIND", "TESTMAP", "TESTPIPES", "ALL", "SIGN", "HELP", "QUIT"};

// ---------------- basic helpers ----------------

// gives the next random number; the state is changed
long long nextRandom(long long &state) {
    state = (state * 48271) % 2147483647;
    return state;
}

// random whole number from lo to hi
int rnd(long long &state, int lo, int hi) {
    return lo + (int)(nextRandom(state) % (hi - lo + 1));
}

// starts the generator for part p of this ID (the state is the output)
void startPart(long long &state, int id, int p) {
    state = (long long)id * 10 + p;
    for (int i = 0; i < 10; i++) nextRandom(state);
}

// adds one number x into the signature S
void addSig(long long &S, long long x) {
    S = (S * 31 + x) % MOD;
}

// absolute value of a whole number
int absVal(int x) {
    return x < 0 ? -x : x;
}

// number of characters in a text
int textLength(const char s[]) {
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

// compares two texts: negative if a<b, 0 if same, positive if a>b
int compareText(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && a[i] == b[i]) i++;
    return (int)a[i] - (int)b[i];
}

// copies text "from" into "to"
void copyText(const char from[], char to[]) {
    int i = 0;
    while (from[i] != '\0') { to[i] = from[i]; i++; }
    to[i] = '\0';
}

// changes small letters of a text to capital letters
void toUpper(char s[]) {
    for (int i = 0; s[i] != '\0'; i++)
        if (s[i] >= 'a' && s[i] <= 'z') s[i] = s[i] - 'a' + 'A';
}

// true if the character is a space, tab or return
bool isBlank(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r';
}

// splits a line into words; returns how many words
int splitWords(const char line[], char words[][WL]) {
    int n = 0, i = 0;
    while (line[i] != '\0') {
        while (isBlank(line[i])) i++;
        if (line[i] == '\0') break;
        int k = 0;
        while (line[i] != '\0' && !isBlank(line[i])) {
            if (n < MAXW && k < WL - 1) { words[n][k] = line[i]; k++; }
            i++;
        }
        if (n < MAXW) { words[n][k] = '\0'; n++; }
    }
    return n;
}

// turns a text of digits into a number; ok tells if it was a good number
int textToNumber(const char s[], bool &ok) {
    int len = textLength(s), v = 0;
    ok = (len >= 1 && len <= 9);
    for (int i = 0; ok && i < len; i++) {
        if (s[i] < '0' || s[i] > '9') ok = false;
        else v = v * 10 + (s[i] - '0');
    }
    return ok ? v : 0;
}

// ---------------- Part 0 ----------------

// fills P[0..12] with the 13 personal parameters of this ID
void computeParams(int id, int P[]) {
    P[0] = 12 + id % 7;
    P[1] = 40 + id % 31;
    P[2] = id % 2;
    P[3] = 10 + id % 6;
    P[4] = 12000 + 500 * (id % 13);
    P[5] = 12 + id % 5;
    P[6] = 16 + (id / 10) % 7;
    P[7] = 5 + (id / 100) % 3;
    P[8] = id % 8;
    P[9] = 2 + (id / 1000) % 3;
    P[10] = 3 + (id / 10000) % 4;
    P[11] = 6 + (id / 7) % 3;
    P[12] = 20 + id % 11;
}

// prints Part 0 (if show) and returns the P0 signature
long long part0(int id, bool show) {
    int P[13];
    long long S = 0;
    computeParams(id, P);
    for (int i = 0; i < 13; i++) addSig(S, P[i]);
    if (show) {
        cout << "=== PART 0: PERSONAL DATA (ID " << id << ") ===" << endl;
        for (int i = 0; i < 13; i++) cout << setw(4) << PNAME[i] << " = " << P[i] << endl;
        cout << "P0 SIGNATURE = " << S << endl;
    }
    return S;
}

// ---------------- Part 1 ----------------

// type number (H=1,S=2,R=3,F=4) from the roll 1..100
int typeFromRoll(int t) {
    if (t <= 8) return 1;
    if (t <= 20) return 2;
    if (t <= 40) return 4;
    return 3;
}

// makes a new code like KD-417 for mohalla i (different from the earlier ones)
void makeCode(long long &st, int i, char code[][7]) {
    bool dup = true;
    while (dup) {
        code[i][0] = (char)('A' + rnd(st, 0, 25));
        code[i][1] = (char)('A' + rnd(st, 0, 25));
        int num = rnd(st, 100, 999);
        code[i][2] = '-';
        code[i][3] = (char)('0' + num / 100);
        code[i][4] = (char)('0' + (num / 10) % 10);
        code[i][5] = (char)('0' + num % 10);
        code[i][6] = '\0';
        dup = false;
        for (int j = 0; j < i; j++)
            if (compareText(code[i], code[j]) == 0) dup = true;
    }
}

// makes all N mohallas of this ID
void genMohallas(int id, int N, int type[], int sz[], char code[][7], long long dem[], int lr[], int lc[]) {
    long long st;
    startPart(st, id, 1);
    for (int i = 0; i < N; i++) {
        type[i] = typeFromRoll(rnd(st, 1, 100));
        sz[i] = rnd(st, LO[type[i]], HI[type[i]]);
        makeCode(st, i, code);
        lr[i] = rnd(st, 0, 99);
        lc[i] = rnd(st, 0, 99);
        dem[i] = (long long)sz[i] * RATE[type[i]];
    }
}

// total demand of all mohallas
long long totalDemand(int N, long long dem[]) {
    long long D = 0;
    for (int i = 0; i < N; i++) D += dem[i];
    return D;
}

// signature of Part 1
long long signPeople(int N, int type[], int sz[], char code[][7], int lr[], int lc[], long long dem[], long long D) {
    long long S = 0;
    for (int i = 0; i < N; i++) {
        addSig(S, type[i]);
        addSig(S, sz[i]);
        for (int k = 0; k < 6; k++) addSig(S, (int)code[i][k]);
        addSig(S, lr[i]);
        addSig(S, lc[i]);
        addSig(S, dem[i]);
    }
    addSig(S, D);
    return S;
}

// prints the mohalla table and the totals per type
void printPeople(int N, int type[], int sz[], char code[][7], int lr[], int lc[], long long dem[], long long D) {
    cout << "No  Code    Type Size   Demand     Location" << endl;
    for (int i = 0; i < N; i++)
        cout << setw(2) << i + 1 << "  " << code[i] << "  " << TLET[type[i]] << "    " << setw(5) << sz[i]
             << setw(10) << dem[i] << "   (" << lr[i] << ", " << lc[i] << ")" << endl;
    for (int t = 1; t <= 4; t++) {
        int cnt = 0;
        long long tot = 0;
        for (int i = 0; i < N; i++)
            if (type[i] == t) { cnt++; tot += dem[i]; }
        cout << "Type " << TLET[t] << ": " << cnt << " mohallas, total demand " << tot << endl;
    }
    cout << "Total demand D = " << D << endl;
}

// prints Part 1 (if show) and returns the P1 signature
long long part1(int id, bool show) {
    int P[13], type[MAXN], sz[MAXN], lr[MAXN], lc[MAXN];
    char code[MAXN][7];
    long long dem[MAXN];
    computeParams(id, P);
    genMohallas(id, P[0], type, sz, code, dem, lr, lc);
    long long D = totalDemand(P[0], dem);
    long long S = signPeople(P[0], type, sz, code, lr, lc, dem, D);
    if (show) {
        cout << "=== PART 1: PEOPLE ===" << endl;
        printPeople(P[0], type, sz, code, lr, lc, dem, D);
        cout << "P1 SIGNATURE = " << S << endl;
    }
    return S;
}

// ---------------- Part 2 ----------------

// true if mohalla i must be served before mohalla j in Policy A
bool servedBefore(int i, int j, int type[], long long dem[], int var) {
    if (type[i] != type[j]) return type[i] < type[j];
    if (dem[i] != dem[j]) return var == 0 ? dem[i] < dem[j] : dem[i] > dem[j];
    return i < j;
}

// selection sort of mohalla numbers into the Policy A serving order
void sortOrder(int N, int order[], int type[], long long dem[], int var) {
    for (int i = 0; i < N; i++) order[i] = i;
    for (int i = 0; i < N - 1; i++) {
        int m = i;
        for (int j = i + 1; j < N; j++)
            if (servedBefore(order[j], order[m], type, dem, var)) m = j;
        int t = order[i]; order[i] = order[m]; order[m] = t;
    }
}

// Policy A: full demand in serving order until the water ends
void policyA(int N, long long V, int order[], long long dem[], long long a[]) {
    long long water = V;
    for (int k = 0; k < N; k++) {
        int i = order[k];
        if (water >= dem[i]) { a[i] = dem[i]; water -= dem[i]; }
        else { a[i] = water; water = 0; }
    }
}

// shares "budget" litres between the masked mohallas (largest remainder method)
void shareProportional(int N, long long budget, long long dem[], int mask[], long long a[]) {
    long long Dsub = 0, rem[MAXN], sumBase = 0;
    int chosen[MAXN];
    for (int i = 0; i < N; i++) if (mask[i]) Dsub += dem[i];
    if (Dsub == 0) return;
    for (int i = 0; i < N; i++) {
        chosen[i] = 0;
        if (!mask[i]) continue;
        a[i] = budget * dem[i] / Dsub;
        rem[i] = budget * dem[i] % Dsub;
        sumBase += a[i];
    }
    long long extra = budget - sumBase;
    while (extra > 0) {
        int best = -1;
        for (int i = 0; i < N; i++)
            if (mask[i] && !chosen[i] && (best == -1 || rem[i] > rem[best])) best = i;
        a[best]++;
        chosen[best] = 1;
        extra--;
    }
}

// Policy B: same percentage for everybody
void policyB(int N, long long V, long long dem[], long long b[]) {
    int mask[MAXN];
    for (int i = 0; i < N; i++) mask[i] = 1;
    shareProportional(N, V, dem, mask, b);
}

// Policy C (mine): hospitals get their share first but at most half of the water;
// the rest of the water is shared by all other mohallas (same percentage)
void policyC(int N, long long V, int type[], long long dem[], long long c[]) {
    int hosp[MAXN], others[MAXN];
    long long DH = 0, DR = 0;
    for (int i = 0; i < N; i++) {
        c[i] = 0;
        hosp[i] = (type[i] == 1) ? 1 : 0;
        others[i] = 1 - hosp[i];
        if (hosp[i]) DH += dem[i]; else DR += dem[i];
    }
    long long Vh = DH;
    if (Vh > V / 2) Vh = V / 2;
    if (V - Vh > DR) Vh = V - DR;
    shareProportional(N, Vh, dem, hosp, c);
    shareProportional(N, V - Vh, dem, others, c);
}

// computes FULL, ZERO, MIN%, AVG% of one policy into out[0..3]
void fourMeasures(int N, long long dem[], long long a[], long long out[]) {
    long long full = 0, zero = 0, mn = 1000000, sum = 0;
    for (int i = 0; i < N; i++) {
        long long pc = a[i] * 100 / dem[i];
        if (a[i] == dem[i]) full++;
        if (a[i] == 0) zero++;
        if (pc < mn) mn = pc;
        sum += pc;
    }
    out[0] = full; out[1] = zero; out[2] = mn; out[3] = sum / N;
}

// copies the demands into out[] and sorts them small to large
void sortedDemands(int N, long long dem[], long long out[]) {
    for (int i = 0; i < N; i++) out[i] = dem[i];
    for (int i = 0; i < N - 1; i++) {
        int m = i;
        for (int j = i + 1; j < N; j++) if (out[j] < out[m]) m = j;
        long long t = out[i]; out[i] = out[m]; out[m] = t;
    }
}

// binary search: how many values are <= X; comps counts comparisons
int binaryCount(int N, long long sorted[], long long X, int &comps) {
    int lo = 0, hi = N;
    comps = 0;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        comps++;
        if (sorted[mid] <= X) lo = mid + 1; else hi = mid;
    }
    return lo;
}

// linear search: how many values are <= X; comps counts comparisons
int linearCount(int N, long long sorted[], long long X, int &comps) {
    int pos = 0;
    comps = 0;
    while (pos < N) {
        comps++;
        if (sorted[pos] > X) break;
        pos++;
    }
    return pos;
}

// prints Part 2 results
void printShare(int N, long long V, int order[], long long dem[], long long a[], long long b[], long long c[],
                long long m[][4], long long xs[], int ans[], int cb[], int cl[]) {
    cout << "V = " << V << endl << "Policy A order:";
    for (int i = 0; i < N; i++) cout << " " << order[i] + 1;
    cout << endl << "No   Demand  PolicyA  PolicyB  PolicyC" << endl;
    for (int i = 0; i < N; i++)
        cout << setw(2) << i + 1 << setw(9) << dem[i] << setw(9) << a[i] << setw(9) << b[i] << setw(9) << c[i] << endl;
    for (int k = 0; k < 3; k++)
        cout << "Policy " << (char)('A' + k) << ": FULL " << m[k][0] << ", ZERO " << m[k][1]
             << ", MIN% " << m[k][2] << ", AVG% " << m[k][3] << endl;
    for (int k = 0; k < 3; k++)
        cout << "X" << k + 1 << " = " << xs[k] << ": answer " << ans[k] << ", binary " << cb[k]
             << " comparisons, linear " << cl[k] << " comparisons" << endl;
}

// prints Part 2 (if show) and returns the P2 signature
long long part2(int id, bool show) {
    int P[13], type[MAXN], sz[MAXN], lr[MAXN], lc[MAXN], order[MAXN];
    int ans[3], cb[3], cl[3];
    char code[MAXN][7];
    long long dem[MAXN], a[MAXN], b[MAXN], c[MAXN], sorted[MAXN], xs[3], m[3][4], S = 0;
    computeParams(id, P);
    int N = P[0];
    genMohallas(id, N, type, sz, code, dem, lr, lc);
    long long V = totalDemand(N, dem) * P[1] / 100;
    sortOrder(N, order, type, dem, P[2]);
    policyA(N, V, order, dem, a);
    policyB(N, V, dem, b);
    policyC(N, V, type, dem, c);
    for (int k = 0; k < 3; k++) fourMeasures(N, dem, k == 0 ? a : (k == 1 ? b : c), m[k]);
    sortedDemands(N, dem, sorted);
    xs[0] = V / N; xs[1] = 50000; xs[2] = 250000;
    for (int k = 0; k < 3; k++) {
        ans[k] = binaryCount(N, sorted, xs[k], cb[k]);
        linearCount(N, sorted, xs[k], cl[k]);
    }
    addSig(S, V);
    for (int i = 0; i < N; i++) addSig(S, a[i]);
    for (int i = 0; i < N; i++) addSig(S, b[i]);
    for (int k = 0; k < 2; k++) for (int x = 0; x < 4; x++) addSig(S, m[k][x]);
    for (int k = 0; k < 3; k++) { addSig(S, xs[k]); addSig(S, ans[k]); addSig(S, cb[k]); addSig(S, cl[k]); }
    if (show) {
        cout << "=== PART 2: SHARING THE WATER ===" << endl;
        printShare(N, V, order, dem, a, b, c, m, xs, ans, cb, cl);
        cout << "P2 SIGNATURE = " << S << endl;
    }
    return S;
}

// ---------------- Part 3 ----------------

// makes the M tanker requests of this ID
void genRequests(int id, int M, int s[], int p[]) {
    long long st;
    startPart(st, id, 3);
    for (int j = 0; j < M; j++) {
        s[j] = rnd(st, 10, 90) * 100;
        p[j] = rnd(st, 1, 9);
    }
}

// recursive search; ver = 1, 2 or 3 chooses the version; counts every call
void search(int ver, int idx, int M, int s[], int p[], int suf[], int Q, int curL, int curP,
            int cur[], int best[], int &bestP, int &bestL, int &calls) {
    calls++;
    if (ver == 3 && curP + suf[idx] < bestP) return;
    if (idx == M) {
        if (curL <= Q && (curP > bestP || (curP == bestP && curL < bestL))) {
            bestP = curP; bestL = curL;
            for (int i = 0; i < M; i++) best[i] = cur[i];
        }
        return;
    }
    if (ver == 1 || curL + s[idx] <= Q) {
        cur[idx] = 1;
        search(ver, idx + 1, M, s, p, suf, Q, curL + s[idx], curP + p[idx], cur, best, bestP, bestL, calls);
    }
    cur[idx] = 0;
    search(ver, idx + 1, M, s, p, suf, Q, curL, curP, cur, best, bestP, bestL, calls);
}

// prepares and runs one version of the search on the first M requests
void runSearch(int ver, int M, int s[], int p[], int Q, int best[], int &bestP, int &bestL, int &calls) {
    int suf[MAXM + 1], cur[MAXM];
    suf[M] = 0;
    for (int i = M - 1; i >= 0; i--) suf[i] = suf[i + 1] + p[i];
    for (int i = 0; i < M; i++) { cur[i] = 0; best[i] = 0; }
    bestP = 0; bestL = 0; calls = 0;
    search(ver, 0, M, s, p, suf, Q, 0, 0, cur, best, bestP, bestL, calls);
}

// prints the numbers of the chosen requests
void printGroup(int M, int best[]) {
    for (int i = 0; i < M; i++) if (best[i]) cout << " " << i + 1;
}

// true if two chosen-groups are the same
bool sameGroup(int M, int a[], int b[]) {
    for (int i = 0; i < M; i++) if (a[i] != b[i]) return false;
    return true;
}

// adds the chosen request numbers (1-based) into the signature
void sigGroup(long long &S, int M, int best[]) {
    for (int i = 0; i < M; i++) if (best[i]) addSig(S, i + 1);
}

// prints Part 3 (if show) and returns the P3 signature
long long part3(int id, bool show) {
    int P[13], s[MAXM], p[MAXM], b1[MAXM], b2[MAXM], b3[MAXM], bs[MAXM];
    int bp1, bl1, c1, bp2, bl2, c2, bp3, bl3, c3, bps, bls, cs;
    long long S = 0;
    computeParams(id, P);
    int M = P[3], Q = P[4];
    genRequests(id, M, s, p);
    runSearch(1, M, s, p, Q, b1, bp1, bl1, c1);
    runSearch(2, M, s, p, Q, b2, bp2, bl2, c2);
    runSearch(3, M, s, p, Q, b3, bp3, bl3, c3);
    bool same = sameGroup(M, b1, b2) && sameGroup(M, b2, b3);
    int Q4 = (s[0] + s[1] + s[2] + s[3]) / 2;
    runSearch(2, 4, s, p, Q4, bs, bps, bls, cs);
    for (int j = 0; j < M; j++) { addSig(S, s[j]); addSig(S, p[j]); }
    sigGroup(S, M, b3);
    addSig(S, bp3); addSig(S, bl3); addSig(S, c1); addSig(S, c2); addSig(S, c3); addSig(S, Q4);
    sigGroup(S, 4, bs);
    addSig(S, bps); addSig(S, bls); addSig(S, cs);
    if (show) {
        cout << "=== PART 3: THE EMERGENCY TANKER (Q = " << Q << ") ===" << endl;
        for (int j = 0; j < M; j++)
            cout << "Request " << j + 1 << ": " << s[j] << " litres, priority " << p[j] << endl;
        cout << "Best group:"; printGroup(M, b3);
        cout << " (" << bl3 << " litres, priority " << bp3 << ")" << endl;
        cout << "Calls: Version 1 = " << c1 << ", Version 2 = " << c2 << ", Version 3 = " << c3 << endl;
        cout << "SAME ANSWER IN ALL VERSIONS: " << (same ? "YES" : "NO") << endl;
        cout << "Small test: Q4 = " << Q4 << ", best group"; printGroup(4, bs);
        cout << " (" << bls << " litres, priority " << bps << "), " << cs << " calls" << endl;
        cout << "P3 SIGNATURE = " << S << endl;
    }
    return S;
}

// ---------------- Part 4 ----------------

// one smoothing round: each cell becomes the average of itself and its neighbours
void smoothOnce(int R, int C, int h[][MAXG]) {
    int nw[MAXG][MAXG];
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            int sum = h[i][j], cnt = 1;
            if (i > 0) { sum += h[i - 1][j]; cnt++; }
            if (i < R - 1) { sum += h[i + 1][j]; cnt++; }
            if (j > 0) { sum += h[i][j - 1]; cnt++; }
            if (j < C - 1) { sum += h[i][j + 1]; cnt++; }
            nw[i][j] = sum / cnt;
        }
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) h[i][j] = nw[i][j];
}

// puts "count" cells of the given value (1 = well, 2 = rock) on free cells
void placeKind(long long &st, int R, int C, int kind[][MAXG], int count, int value) {
    for (int k = 0; k < count; k++) {
        int r, c;
        do {
            r = rnd(st, 0, R - 1);
            c = rnd(st, 0, C - 1);
        } while (kind[r][c] != 0);
        kind[r][c] = value;
    }
}

// the storm: fills rain[][] in mm
void makeStorm(long long &st, int R, int C, int kind[][MAXG], int rain[][MAXG]) {
    int sr = rnd(st, 0, R - 1);
    int sc = rnd(st, 0, C - 1);
    int P = rnd(st, 60, 120);
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            int v = P - 6 * (absVal(i - sr) + absVal(j - sc));
            rain[i][j] = (v < 0 || kind[i][j] == 2) ? 0 : v;
        }
}

// builds the whole map of this ID (heights, wells, rocks, rain)
void genMap(int id, int P[], int h[][MAXG], int kind[][MAXG], int rain[][MAXG]) {
    long long st;
    int R = P[5], C = P[6];
    startPart(st, id, 4);
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) { kind[i][j] = 0; h[i][j] = rnd(st, 0, 499); }
    for (int k = 0; k < P[7]; k++) smoothOnce(R, C, h);
    int cr = rnd(st, 0, R - 1);
    int cc = rnd(st, 0, C - 1);
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) h[i][j] += 12 * (absVal(i - cr) + absVal(j - cc));
    placeKind(st, R, C, kind, P[9], 1);
    placeKind(st, R, C, kind, P[10], 2);
    makeStorm(st, R, C, kind, rain);
}

// row step of a direction letter
int stepRow(char ch) {
    if (ch == 'N') return -1;
    if (ch == 'S') return 1;
    return 0;
}

// column step of a direction letter
int stepCol(char ch) {
    if (ch == 'E') return 1;
    if (ch == 'W') return -1;
    return 0;
}

// finds where the water of each cell goes next (fr, fc); a sink points to itself
void buildFlow(int R, int C, int dir, int h[][MAXG], int kind[][MAXG], int fr[][MAXG], int fc[][MAXG]) {
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            fr[i][j] = i; fc[i][j] = j;
            if (kind[i][j] != 0) continue;
            int low = h[i][j];
            for (int k = 0; k < 4; k++) {
                int ni = i + stepRow(DIRS[dir][k]), nj = j + stepCol(DIRS[dir][k]);
                if (ni < 0 || nj < 0 || ni >= R || nj >= C || kind[ni][nj] == 2) continue;
                if (h[ni][nj] < low) { low = h[ni][nj]; fr[i][j] = ni; fc[i][j] = nj; }
            }
        }
}

// recursive sink finder WITH memory
void sinkMem(int r, int c, int &sr, int &sc, int fr[][MAXG], int fc[][MAXG], int mr[][MAXG], int mc[][MAXG], int &calls) {
    calls++;
    if (mr[r][c] != -1) { sr = mr[r][c]; sc = mc[r][c]; return; }
    if (fr[r][c] == r && fc[r][c] == c) { sr = r; sc = c; }
    else sinkMem(fr[r][c], fc[r][c], sr, sc, fr, fc, mr, mc, calls);
    mr[r][c] = sr; mc[r][c] = sc;
}

// recursive sink finder WITHOUT memory
void sinkNoMem(int r, int c, int &sr, int &sc, int fr[][MAXG], int fc[][MAXG], int &calls) {
    calls++;
    if (fr[r][c] == r && fc[r][c] == c) { sr = r; sc = c; }
    else sinkNoMem(fr[r][c], fc[r][c], sr, sc, fr, fc, calls);
}

// calls both finders for every non-rock cell; sr, sc keep the answers
void findAllSinks(int R, int C, int kind[][MAXG], int fr[][MAXG], int fc[][MAXG],
                  int sr[][MAXG], int sc[][MAXG], int &callsMem, int &callsNo) {
    int mr[MAXG][MAXG], mc[MAXG][MAXG];
    callsMem = 0; callsNo = 0;
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) { mr[i][j] = -1; mc[i][j] = -1; }
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            sr[i][j] = -1; sc[i][j] = -1;
            if (kind[i][j] == 2) continue;
            int a, b, x, y;
            sinkMem(i, j, a, b, fr, fc, mr, mc, callsMem);
            sr[i][j] = a; sc[i][j] = b;
            sinkNoMem(i, j, x, y, fr, fc, callsNo);
        }
}

// true if sink (r1,c1) must get an earlier name than sink (r2,c2)
bool sinkBefore(int h[][MAXG], int r1, int c1, int r2, int c2) {
    if (h[r1][c1] != h[r2][c2]) return h[r1][c1] < h[r2][c2];
    if (r1 != r2) return r1 < r2;
    return c1 < c2;
}

// lists the sinks, sorts them, gives basin numbers; returns the number of basins
int nameBasins(int R, int C, int h[][MAXG], int kind[][MAXG], int fr[][MAXG], int fc[][MAXG],
               int basin[][MAXG], int sr[][MAXG], int sc[][MAXG], int srow[], int scol[]) {
    int n = 0, idx[MAXG][MAXG];
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            idx[i][j] = -1;
            if (kind[i][j] != 2 && fr[i][j] == i && fc[i][j] == j) { srow[n] = i; scol[n] = j; n++; }
        }
    for (int a = 0; a < n - 1; a++) {
        int m = a;
        for (int b = a + 1; b < n; b++)
            if (sinkBefore(h, srow[b], scol[b], srow[m], scol[m])) m = b;
        int t = srow[a]; srow[a] = srow[m]; srow[m] = t;
        t = scol[a]; scol[a] = scol[m]; scol[m] = t;
    }
    for (int k = 0; k < n; k++) idx[srow[k]][scol[k]] = k;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            basin[i][j] = (kind[i][j] == 2) ? -1 : idx[sr[i][j]][sc[i][j]];
    return n;
}

// counts the cells and the water of every basin
void basinStats(int R, int C, int nb, int basin[][MAXG], int rain[][MAXG], int cells[], long long water[]) {
    for (int k = 0; k < nb; k++) { cells[k] = 0; water[k] = 0; }
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            if (basin[i][j] >= 0) {
                cells[basin[i][j]]++;
                water[basin[i][j]] += (long long)rain[i][j] * 200;
            }
}

// does the whole water analysis of a map; returns the number of basins
int analyse(int R, int C, int dir, int h[][MAXG], int kind[][MAXG], int rain[][MAXG], int fr[][MAXG],
            int fc[][MAXG], int basin[][MAXG], int srow[], int scol[], int cells[], long long water[],
            int &callsMem, int &callsNo) {
    int sr[MAXG][MAXG], sc[MAXG][MAXG];
    buildFlow(R, C, dir, h, kind, fr, fc);
    findAllSinks(R, C, kind, fr, fc, sr, sc, callsMem, callsNo);
    int nb = nameBasins(R, C, h, kind, fr, fc, basin, sr, sc, srow, scol);
    basinStats(R, C, nb, basin, rain, cells, water);
    return nb;
}

// letter name of basin number k: A..Z then a..z ('#' for rocks)
char basinLetter(int k) {
    if (k < 0) return '#';
    if (k < 26) return (char)('A' + k);
    if (k < 52) return (char)('a' + k - 26);
    return '?';
}

// the symbol of one cell in the flow map
char flowChar(int r, int c, int kind[][MAXG], int fr[][MAXG], int fc[][MAXG]) {
    if (kind[r][c] == 2) return '#';
    if (kind[r][c] == 1) return 'W';
    if (fr[r][c] == r && fc[r][c] == c) return 'o';
    if (fr[r][c] < r) return '^';
    if (fr[r][c] > r) return 'v';
    return fc[r][c] > c ? '>' : '<';
}

// prints the height map
void printHeights(int R, int C, int h[][MAXG]) {
    cout << "Height map:" << endl;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << setw(5) << h[i][j];
        cout << endl;
    }
}

// prints the flow map
void printFlow(int R, int C, int kind[][MAXG], int fr[][MAXG], int fc[][MAXG]) {
    cout << "Flow map:" << endl;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << flowChar(i, j, kind, fr, fc) << ' ';
        cout << endl;
    }
}

// prints the basin map
void printBasinMap(int R, int C, int basin[][MAXG]) {
    cout << "Basin map:" << endl;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << basinLetter(basin[i][j]) << ' ';
        cout << endl;
    }
}

// prints the basin table
void printBasinTable(int nb, int srow[], int scol[], int h[][MAXG], int kind[][MAXG], int cells[], long long water[]) {
    cout << "Basin  Sink(r,c)  Height  Kind     Cells  Water(litres)" << endl;
    for (int k = 0; k < nb; k++)
        cout << setw(3) << basinLetter(k) << "    (" << srow[k] << "," << scol[k] << ")" << setw(9)
             << h[srow[k]][scol[k]] << "  " << (kind[srow[k]][scol[k]] == 1 ? "WELL   " : "NATURAL")
             << setw(7) << cells[k] << setw(12) << water[k] << endl;
}

// signature of Part 4
long long signMap(int R, int C, int h[][MAXG], int basin[][MAXG], int nb, int srow[], int scol[],
                  int cells[], long long water[], int cm, int cn) {
    long long S = 0;
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) addSig(S, h[i][j]);
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) addSig(S, (int)basinLetter(basin[i][j]));
    for (int k = 0; k < nb; k++) {
        addSig(S, srow[k]); addSig(S, scol[k]); addSig(S, cells[k]); addSig(S, water[k]);
    }
    addSig(S, cm);
    addSig(S, cn);
    return S;
}

// prints Part 4 (if show) and returns the P4 signature
long long part4(int id, bool show) {
    int P[13], h[MAXG][MAXG], kind[MAXG][MAXG], rain[MAXG][MAXG], fr[MAXG][MAXG], fc[MAXG][MAXG];
    int basin[MAXG][MAXG], srow[900], scol[900], cells[900], cm, cn;
    long long water[900];
    computeParams(id, P);
    genMap(id, P, h, kind, rain);
    int R = P[5], C = P[6];
    int nb = analyse(R, C, P[8], h, kind, rain, fr, fc, basin, srow, scol, cells, water, cm, cn);
    long long S = signMap(R, C, h, basin, nb, srow, scol, cells, water, cm, cn);
    if (show) {
        cout << "=== PART 4: MAP THE VALLEY ===" << endl;
        printHeights(R, C, h);
        printFlow(R, C, kind, fr, fc);
        printBasinMap(R, C, basin);
        printBasinTable(nb, srow, scol, h, kind, cells, water);
        cout << "Calls with memory: " << cm << ", without memory: " << cn << endl;
        cout << "P4 SIGNATURE = " << S << endl;
    }
    return S;
}

// ---------------- Part 5 ----------------

// makes the pipe matrix A of this ID
void genPipes(int id, int n, int A[][MAXP]) {
    long long st;
    startPart(st, id, 5);
    for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) A[u][v] = 0;
    for (int u = 0; u < n; u++)
        for (int v = u + 1; v < n; v++)
            if (rnd(st, 1, 100) <= 40) { A[u][v] = 1; A[v][u] = 1; }
    for (int v = 1; v < n; v++) {
        bool any = false;
        for (int u = 0; u < v; u++) if (A[u][v]) any = true;
        if (!any) { A[v - 1][v] = 1; A[v][v - 1] = 1; }
    }
}

// lists the pipes in order (first letter, then second); returns how many
int listPipes(int n, int A[][MAXP], int pu[], int pv[]) {
    int np = 0;
    for (int u = 0; u < n; u++)
        for (int v = u + 1; v < n; v++)
            if (A[u][v]) { pu[np] = u; pv[np] = v; np++; }
    return np;
}

// copies the 0/1 matrix into a long long matrix
void toLong(int n, int A[][MAXP], long long M[][MAXP]) {
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) M[i][j] = A[i][j];
}

// true if two matrices are the same
bool sameMatrix(int n, long long a[][MAXP], long long b[][MAXP]) {
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (a[i][j] != b[i][j]) return false;
    return true;
}

// res = a x b with remainder 1000003; adds 1 to mults
void mulMat(int n, long long a[][MAXP], long long b[][MAXP], long long res[][MAXP], int &mults) {
    long long t[MAXP][MAXP];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            long long s = 0;
            for (int k = 0; k < n; k++) s = (s + (a[i][k] * b[k][j]) % WMOD) % WMOD;
            t[i][j] = s;
        }
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) res[i][j] = t[i][j];
    mults++;
}

// Method 1: W = A, then K-1 times W = W x A
void walkRepeated(int n, long long A[][MAXP], long long W[][MAXP], int K, int &mults) {
    mults = 0;
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) W[i][j] = A[i][j];
    for (int t = 1; t < K; t++) mulMat(n, W, A, W, mults);
}

// Method 2: recursive power of the matrix
void powerRec(int n, long long A[][MAXP], int k, long long res[][MAXP], int &mults) {
    if (k == 1) {
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) res[i][j] = A[i][j];
        return;
    }
    long long H[MAXP][MAXP], Pm[MAXP][MAXP];
    powerRec(n, A, k / 2, H, mults);
    mulMat(n, H, H, Pm, mults);
    if (k % 2 == 1) mulMat(n, Pm, A, Pm, mults);
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) res[i][j] = Pm[i][j];
}

// recursive determinant (expands along row 0, also for zeros); counts calls
long long detRec(long long m[][MAXP], int s, int &calls) {
    calls++;
    if (s == 1) return m[0][0];
    long long total = 0, sub[MAXP][MAXP];
    for (int col = 0; col < s; col++) {
        for (int i = 1; i < s; i++) {
            int cc = 0;
            for (int j = 0; j < s; j++) {
                if (j == col) continue;
                sub[i - 1][cc] = m[i][j];
                cc++;
            }
        }
        long long d = detRec(sub, s - 1, calls);
        if (col % 2 == 0) total += m[0][col] * d; else total -= m[0][col] * d;
    }
    return total;
}

// recursive visit: marks every reservoir reachable from u in graph G
void visitNode(int u, int n, int G[][MAXP], int vis[]) {
    vis[u] = 1;
    for (int v = 0; v < n; v++)
        if (G[u][v] && !vis[v]) visitNode(v, n, G, vis);
}

// true if the chosen pipes (sel[0..cnt-1]) connect all reservoirs
bool groupConnected(int n, int cnt, int sel[], int pu[], int pv[]) {
    int G[MAXP][MAXP], vis[MAXP];
    for (int i = 0; i < n; i++) { vis[i] = 0; for (int j = 0; j < n; j++) G[i][j] = 0; }
    for (int k = 0; k < cnt; k++) { G[pu[sel[k]]][pv[sel[k]]] = 1; G[pv[sel[k]]][pu[sel[k]]] = 1; }
    visitNode(0, n, G, vis);
    for (int i = 0; i < n; i++) if (!vis[i]) return false;
    return true;
}

// recursive: makes every group of "need" pipes in increasing order and tests it
void chooseGroups(int pos, int cnt, int need, int np, int pu[], int pv[], int n, int sel[], int &groups, int &plans) {
    if (cnt == need) {
        groups++;
        if (groupConnected(n, cnt, sel, pu, pv)) plans++;
        return;
    }
    if (np - pos < need - cnt) return;
    sel[cnt] = pos;
    chooseGroups(pos + 1, cnt + 1, need, np, pu, pv, n, sel, groups, plans);
    chooseGroups(pos + 1, cnt, need, np, pu, pv, n, sel, groups, plans);
}

// counts the pipe plans in both ways
void plansBoth(int n, int A[][MAXP], long long &detPlans, int &detCalls, int &groups, int &plans) {
    long long L[MAXP][MAXP];
    int pu[40], pv[40], sel[MAXP];
    detCalls = 0; groups = 0; plans = 0; detPlans = 1;
    for (int i = 0; i < n; i++) {
        int deg = 0;
        for (int j = 0; j < n; j++) { L[i][j] = (i != j && A[i][j]) ? -1 : 0; if (A[i][j]) deg++; }
        L[i][i] = deg;
    }
    if (n >= 2) detPlans = detRec(L, n - 1, detCalls);
    int np = listPipes(n, A, pu, pv);
    if (n >= 2) chooseGroups(0, 0, n - 1, np, pu, pv, n, sel, groups, plans);
}

// prints "AB AC ..." the pipe list
void printPipeList(int np, int pu[], int pv[]) {
    cout << "Pipes (" << np << "):";
    for (int k = 0; k < np; k++) cout << " " << (char)('A' + pu[k]) << (char)('A' + pv[k]);
    cout << endl;
}

// prints a matrix with the given column width
void printMatrix(int n, long long M[][MAXP], int w) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << setw(w) << M[i][j];
        cout << endl;
    }
}

// prints Part 5 (if show) and returns the P5 signature
long long part5(int id, bool show) {
    int P[13], A[MAXP][MAXP], pu[40], pv[40], m1, m2, detCalls, groups, plans;
    long long LA[MAXP][MAXP], W1[MAXP][MAXP], W2[MAXP][MAXP], sq[MAXP][MAXP], detPlans, S = 0;
    computeParams(id, P);
    int n = P[11];
    genPipes(id, n, A);
    int np = listPipes(n, A, pu, pv);
    toLong(n, A, LA);
    walkRepeated(n, LA, W1, P[12], m1);
    m2 = 0;
    powerRec(n, LA, P[12], W2, m2);
    int dummy = 0;
    mulMat(n, LA, LA, sq, dummy);
    plansBoth(n, A, detPlans, detCalls, groups, plans);
    addSig(S, n); addSig(S, np);
    for (int k = 0; k < np; k++) { addSig(S, pu[k]); addSig(S, pv[k]); }
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) addSig(S, W1[i][j]);
    addSig(S, m1); addSig(S, m2); addSig(S, detPlans); addSig(S, detCalls); addSig(S, groups); addSig(S, plans);
    if (show) {
        cout << "=== PART 5: RESERVOIRS (NR = " << n << ", K = " << P[12] << ") ===" << endl;
        printPipeList(np, pu, pv);
        cout << "Matrix A:" << endl; printMatrix(n, LA, 2);
        cout << "Diagonal of A^2 (= pipes at each reservoir):";
        for (int i = 0; i < n; i++) cout << " " << sq[i][i];
        cout << endl << "Matrix W = A^K (mod 1000003):" << endl; printMatrix(n, W1, 8);
        cout << "Same matrix by both methods: " << (sameMatrix(n, W1, W2) ? "YES" : "NO") << endl;
        cout << "Multiplications: Method 1 = " << m1 << ", Method 2 = " << m2 << endl;
        cout << "Plans by determinant: " << detPlans << " (det calls " << detCalls << ")" << endl;
        cout << "Plans by groups: " << plans << " (groups checked " << groups << ")" << endl;
        cout << "P5 SIGNATURE = " << S << endl;
    }
    return S;
}

// ---------------- Part 6 ----------------

// writes a positive number as digits into out starting at pos; returns the new position
int writeNumber(char out[], int pos, int x) {
    char tmp[12];
    int n = 0;
    while (x > 0) { tmp[n] = (char)('0' + x % 10); n++; x /= 10; }
    while (n > 0) { n--; out[pos] = tmp[n]; pos++; }
    return pos;
}

// run-length encodes one row into out at pos; returns the new position
int encodeRow(int C, char row[], char out[], int pos) {
    int i = 0;
    while (i < C) {
        int j = i;
        while (j < C && row[j] == row[i]) j++;
        if (j - i > 1) pos = writeNumber(out, pos, j - i);
        out[pos] = row[i];
        pos++;
        i = j;
    }
    return pos;
}

// builds the SMS report text; returns its length
int buildReport(int id, int R, int C, char letters[][MAXG], char out[]) {
    const char head[] = "KAREZ";
    int pos = 0;
    for (int i = 0; i < 5; i++) { out[pos] = head[i]; pos++; }
    for (int d = 100000; d >= 1; d /= 10) { out[pos] = (char)('0' + (id / d) % 10); pos++; }
    out[pos] = ':'; pos++;
    for (int r = 0; r < R; r++) {
        pos = encodeRow(C, letters[r], out, pos);
        if (r < R - 1) { out[pos] = '/'; pos++; }
    }
    out[pos] = '\0';
    return pos;
}

// hash of a text
long long hashText(const char s[], int len) {
    long long h = 0;
    for (int i = 0; i < len; i++) h = (h * 131 + (int)s[i]) % MOD;
    return h;
}

// decodes the report back into a map
void decodeReport(const char rep[], int R, int C, char back[][MAXG]) {
    int p = 0;
    while (rep[p] != '\0' && rep[p] != ':') p++;
    if (rep[p] == ':') p++;
    for (int r = 0; r < R; r++) {
        int c = 0;
        while (rep[p] != '\0' && rep[p] != '/') {
            int cnt = 0;
            while (rep[p] >= '0' && rep[p] <= '9') { cnt = cnt * 10 + (rep[p] - '0'); p++; }
            if (cnt == 0) cnt = 1;
            for (int k = 0; k < cnt && c < C; k++) { back[r][c] = rep[p]; c++; }
            p++;
        }
        if (rep[p] == '/') p++;
    }
}

// true if two char maps are the same
bool sameChars(int R, int C, char a[][MAXG], char b[][MAXG]) {
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) if (a[i][j] != b[i][j]) return false;
    return true;
}

// gives water to mohallas from their basins; fills bas[], got[], cut and spare
void basinSupply(int N, int R, int C, int lr[], int lc[], long long dem[], int kind[][MAXG], int basin[][MAXG],
                 int nb, long long water[], int bas[], long long got[], int &cut, long long &spare) {
    int mask[MAXN];
    cut = 0; spare = 0;
    for (int i = 0; i < N; i++) {
        int r = lr[i] * R / 100, c = lc[i] * C / 100;
        got[i] = 0;
        if (kind[r][c] == 2) { bas[i] = -1; cut++; } else bas[i] = basin[r][c];
    }
    for (int k = 0; k < nb; k++) {
        long long tot = 0;
        for (int i = 0; i < N; i++) { mask[i] = (bas[i] == k) ? 1 : 0; if (mask[i]) tot += dem[i]; }
        if (tot <= water[k]) {
            for (int i = 0; i < N; i++) if (mask[i]) got[i] = dem[i];
            spare += water[k] - tot;
        } else shareProportional(N, water[k], dem, mask, got);
    }
}

// prints the supply table and totals
void printSupply(int N, char code[][7], int bas[], long long dem[], long long got[], long long delivered, int cut, long long spare) {
    cout << "No  Code    Basin  Demand  Received  Percent" << endl;
    for (int i = 0; i < N; i++)
        cout << setw(2) << i + 1 << "  " << code[i] << "   " << basinLetter(bas[i]) << setw(10) << dem[i]
             << setw(9) << got[i] << setw(7) << got[i] * 100 / dem[i] << "%" << endl;
    cout << "Delivered " << delivered << " litres, cut off " << cut << ", water left " << spare << " litres" << endl;
}

// prints Part 6 (if show) and returns the P6 signature
long long part6(int id, bool show) {
    int P[13], type[MAXN], sz[MAXN], lr[MAXN], lc[MAXN], bas[MAXN], cut, cm, cn;
    int h[MAXG][MAXG], kind[MAXG][MAXG], rain[MAXG][MAXG], fr[MAXG][MAXG], fc[MAXG][MAXG], basin[MAXG][MAXG];
    int srow[900], scol[900], cells[900];
    char code[MAXN][7], letters[MAXG][MAXG], back[MAXG][MAXG], rep[1500];
    long long dem[MAXN], got[MAXN], water[900], spare, S = 0, delivered = 0;
    computeParams(id, P);
    int N = P[0], R = P[5], C = P[6];
    genMohallas(id, N, type, sz, code, dem, lr, lc);
    genMap(id, P, h, kind, rain);
    int nb = analyse(R, C, P[8], h, kind, rain, fr, fc, basin, srow, scol, cells, water, cm, cn);
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) letters[i][j] = basinLetter(basin[i][j]);
    int len = buildReport(id, R, C, letters, rep);
    long long hs = hashText(rep, len);
    decodeReport(rep, R, C, back);
    basinSupply(N, R, C, lr, lc, dem, kind, basin, nb, water, bas, got, cut, spare);
    for (int i = 0; i < N; i++) delivered += got[i];
    addSig(S, len); addSig(S, (len + 159) / 160); addSig(S, hs);
    for (int i = 0; i < N; i++) { addSig(S, (int)basinLetter(bas[i])); addSig(S, got[i]); }
    addSig(S, delivered); addSig(S, spare);
    if (show) {
        cout << "=== PART 6: CONTROL ROOM ===" << endl << "Report: " << rep << endl;
        cout << "Length " << len << ", SMS needed " << (len + 159) / 160 << ", hash " << hs << endl;
        cout << "ROUND TRIP: " << (sameChars(R, C, letters, back) ? "OK" : "FAILED") << endl;
        printSupply(N, code, bas, dem, got, delivered, cut, spare);
        cout << "P6 SIGNATURE = " << S << endl;
    }
    return S;
}

// ---------------- commands ----------------

// prints P0..P6 and FINAL
void printSignatures(int id) {
    long long s[7], fin = 0;
    s[0] = part0(id, false); s[1] = part1(id, false); s[2] = part2(id, false); s[3] = part3(id, false);
    s[4] = part4(id, false); s[5] = part5(id, false); s[6] = part6(id, false);
    for (int i = 0; i < 7; i++) { cout << "P" << i << " SIGNATURE = " << s[i] << endl; addSig(fin, s[i]); }
    cout << "FINAL = " << fin << endl;
}

// prints all parts and then the signatures
void cmdAll(int id) {
    part0(id, true); part1(id, true); part2(id, true); part3(id, true);
    part4(id, true); part5(id, true); part6(id, true);
    printSignatures(id);
}

// prints the list of commands
void printHelp() {
    cout << "Commands: ID n, PARAMS, PEOPLE, SHARE, TANKER, MAP, PIPES, REPORT, FIND code," << endl;
    cout << "          TESTMAP r c, TESTPIPES n m, ALL, SIGN, HELP, QUIT" << endl;
}

// FIND: binary search of a code in the sorted list of codes
void cmdFind(int id, char words[][WL], int nw) {
    int P[13], type[MAXN], sz[MAXN], lr[MAXN], lc[MAXN], ord[MAXN];
    char code[MAXN][7];
    long long dem[MAXN];
    if (nw < 2) { cout << "ERROR: missing value" << endl; return; }
    computeParams(id, P);
    int N = P[0];
    genMohallas(id, N, type, sz, code, dem, lr, lc);
    for (int i = 0; i < N; i++) ord[i] = i;
    for (int i = 0; i < N - 1; i++) {
        int m = i;
        for (int j = i + 1; j < N; j++) if (compareText(code[ord[j]], code[ord[m]]) < 0) m = j;
        int t = ord[i]; ord[i] = ord[m]; ord[m] = t;
    }
    toUpper(words[1]);
    int lo = 0, hi = N - 1, comps = 0, found = -1;
    while (lo <= hi && found < 0) {
        int mid = (lo + hi) / 2, cmp = compareText(words[1], code[ord[mid]]);
        comps++;
        if (cmp == 0) found = ord[mid]; else if (cmp < 0) hi = mid - 1; else lo = mid + 1;
    }
    if (found < 0) { cout << words[1] << " not found (" << comps << " comparisons)" << endl; return; }
    cout << "Mohalla " << found + 1 << " (" << code[found] << ") type " << TLET[type[found]] << ", size " << sz[found]
         << ", demand " << dem[found] << ", location (" << lr[found] << ", " << lc[found] << "), found with "
         << comps << " comparisons" << endl;
}

// reads two numbers after the command word; false if there is an error (message printed)
bool readTwo(char words[][WL], int nw, int &x, int &y) {
    bool ok1, ok2;
    if (nw < 3) { cout << "ERROR: missing value" << endl; return false; }
    x = textToNumber(words[1], ok1);
    y = textToNumber(words[2], ok2);
    if (!ok1 || !ok2) { cout << "ERROR: bad number" << endl; return false; }
    return true;
}

// TESTMAP r c: reads r lines of c heights and analyses that small map
void cmdTestMap(int id, char words[][WL], int nw) {
    int r, c, P[13], h[MAXG][MAXG], kind[MAXG][MAXG], rain[MAXG][MAXG], fr[MAXG][MAXG], fc[MAXG][MAXG];
    int basin[MAXG][MAXG], srow[900], scol[900], cells[900], cm, cn;
    long long water[900];
    char line[401], w[MAXW][WL];
    if (!readTwo(words, nw, r, c)) return;
    if (r < 1 || c < 1 || r > MAXG || c > MAXG) { cout << "ERROR: bad number" << endl; return; }
    computeParams(id, P);
    for (int i = 0; i < r; i++) {
        cin.getline(line, 401);
        int n = splitWords(line, w);
        for (int j = 0; j < c; j++) {
            bool ok;
            h[i][j] = (j < n) ? textToNumber(w[j], ok) : 0;
            kind[i][j] = 0; rain[i][j] = 0;
        }
    }
    int nb = analyse(r, c, P[8], h, kind, rain, fr, fc, basin, srow, scol, cells, water, cm, cn);
    printFlow(r, c, kind, fr, fc);
    printBasinMap(r, c, basin);
    printBasinTable(nb, srow, scol, h, kind, cells, water);
    cout << "Calls with memory: " << cm << ", without memory: " << cn << endl;
}

// TESTPIPES n m: reads m pipes like "A B" and counts the plans both ways
void cmdTestPipes(char words[][WL], int nw) {
    int n, m, A[MAXP][MAXP], detCalls, groups, plans;
    long long detPlans;
    char line[101], w[MAXW][WL];
    if (!readTwo(words, nw, n, m)) return;
    if (n < 2 || n > MAXP || m < 0 || m > 28) { cout << "ERROR: bad number" << endl; return; }
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) A[i][j] = 0;
    for (int k = 0; k < m; k++) {
        cin.getline(line, 101);
        int cnt = splitWords(line, w);
        if (cnt < 2) { cout << "ERROR: missing value" << endl; continue; }
        toUpper(w[0]); toUpper(w[1]);
        int u = w[0][0] - 'A', v = w[1][0] - 'A';
        if (u < 0 || v < 0 || u >= n || v >= n || u == v) { cout << "ERROR: bad number" << endl; continue; }
        A[u][v] = 1; A[v][u] = 1;
    }
    plansBoth(n, A, detPlans, detCalls, groups, plans);
    cout << "Plans by determinant: " << detPlans << " (det calls " << detCalls << ")" << endl;
    cout << "Plans by groups: " << plans << " (groups checked " << groups << ")" << endl;
}

// ID n: checks and sets the ID, then prints Part 0
void setId(char words[][WL], int nw, int &id, bool &idSet) {
    bool ok;
    if (nw < 2) { cout << "ERROR: missing value" << endl; return; }
    int v = textToNumber(words[1], ok);
    if (!ok) { cout << "ERROR: bad number" << endl; return; }
    if (v > 999999) { cout << "ERROR: ID must be from 0 to 999999" << endl; return; }
    id = v; idSet = true;
    part0(id, true);
}

// number of the command word (1..15) or 0 if unknown
int commandNumber(const char w[]) {
    for (int i = 0; i < 15; i++) if (compareText(w, CMDS[i]) == 0) return i + 1;
    return 0;
}

// runs one command
void runCommand(int cmd, char words[][WL], int nw, int &id, bool &idSet) {
    if (cmd == 0) { cout << "ERROR: unknown command" << endl; return; }
    if (cmd != 1 && cmd != 14 && !idSet) { cout << "ERROR: give ID first" << endl; return; }
    switch (cmd) {
        case 1: setId(words, nw, id, idSet); break;
        case 2: part0(id, true); break;
        case 3: part1(id, true); break;
        case 4: part2(id, true); break;
        case 5: part3(id, true); break;
        case 6: part4(id, true); break;
        case 7: part5(id, true); break;
        case 8: part6(id, true); break;
        case 9: cmdFind(id, words, nw); break;
        case 10: cmdTestMap(id, words, nw); break;
        case 11: cmdTestPipes(words, nw); break;
        case 12: cmdAll(id); break;
        case 13: printSignatures(id); break;
        case 14: printHelp(); break;
    }
}

// reads commands line by line until QUIT or end of input
void controlRoom() {
    char line[101], words[MAXW][WL];
    int id = 0;
    bool idSet = false;
    cout << "KAREZ-26 by " << NAME_TEXT << ", CMS ID " << CMS_TEXT << endl;
    while (cin.getline(line, 101)) {
        int nw = splitWords(line, words);
        if (nw == 0) continue;
        cout << ">> " << line << endl;
        toUpper(words[0]);
        int cmd = commandNumber(words[0]);
        if (cmd == 15) break;
        runCommand(cmd, words, nw, id, idSet);
    }
}

int main() {
    controlRoom();
    return 0;
}