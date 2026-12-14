#include <iostream>
#include <iomanip>
using namespace std;

const int MAX_N = 25;
const int MAX_M = 20;
const int MAX_R = 25;
const int MAX_C = 25;
const int MAX_BASINS = 52;
const int MAX_NR = 15;
const int MAX_EDGES = 120;

// ==========================================
// PART 0: RNG, Signature & Parameters
// ==========================================

// [Part 0] Advances the LCG pseudo-random state and returns the updated state value.
long long nextRandom(long long &state) {
    state = (state * 48271) % 2147483647;
    return state;
}

// [Part 0] Generates a uniformly distributed random integer in the inclusive range [lo, hi].
long long rnd(long long &state, long long lo, long long hi) {
    return lo + nextRandom(state) % (hi - lo + 1);
}

// [Part 0] Seeds the RNG state for part p using the student ID and runs 10 warm-up draws.
void startPart(long long &state, long long currentID, int p) {
    state = currentID * 10 + p;
    for (int i = 0; i < 10; i++) {
        nextRandom(state);
    }
}

// [Part 0] Folds a single integer value x into the rolling modular signature S.
void addSignature(long long &S, long long x) {
    S = (S * 31 + x) % 1000000007;
}

// [Part 0] Computes all 13 personal simulation parameters deterministically from the student ID.
void computeParameters(long long id, long long &N, long long &PCT, long long &VAR,
                       long long &M, long long &Omega, long long &R, long long &C,
                       long long &SM, long long &DIR, long long &KW, long long &KB,
                       long long &NR, long long &K) {
    N = 12 + id % 7;
    PCT = 40 + id % 31;
    VAR = id % 2;
    M = 10 + id % 6;
    Omega = 12000 + 500 * (id % 13);
    R = 12 + id % 5;
    C = 16 + (id / 10) % 7;
    SM = 5 + (id / 100) % 3;
    DIR = id % 8;
    KW = 2 + (id / 1000) % 3;
    KB = 3 + (id / 10000) % 4;
    NR = 6 + (id / 7) % 3;
    K = 20 + id % 11;
}

// [Part 0] Prints all 13 personal parameters in order to standard output.
void printParams(long long N, long long PCT, long long VAR, long long M,
                 long long Omega, long long R, long long C, long long SM,
                 long long DIR, long long KW, long long KB, long long NR,
                 long long K) {
    cout << "N = " << N << endl;
    cout << "PCT = " << PCT << endl;
    cout << "VAR = " << VAR << endl;
    cout << "M = " << M << endl;
    cout << "Omega = " << Omega << endl;
    cout << "R = " << R << endl;
    cout << "C = " << C << endl;
    cout << "SM = " << SM << endl;
    cout << "DIR = " << DIR << endl;
    cout << "KW = " << KW << endl;
    cout << "KB = " << KB << endl;
    cout << "NR = " << NR << endl;
    cout << "K = " << K << endl;
}

// [Part 0] Computes and returns the Part 0 signature from parameters N through K.
long long getP0Signature(long long N, long long PCT, long long VAR, long long M,
                         long long Omega, long long R, long long C, long long SM,
                         long long DIR, long long KW, long long KB, long long NR,
                         long long K) {
    long long S = 0;
    addSignature(S, N); addSignature(S, PCT); addSignature(S, VAR);
    addSignature(S, M); addSignature(S, Omega); addSignature(S, R);
    addSignature(S, C); addSignature(S, SM); addSignature(S, DIR);
    addSignature(S, KW); addSignature(S, KB); addSignature(S, NR);
    addSignature(S, K);
    return S;
}

// ==========================================
// PART 1: The People of the Valley
// ==========================================

// [Part 1] Returns the water demand rate (litres per size unit) for a given mohalla type.
long long getRate(char type) {
    if (type == 'H') return 120;
    if (type == 'S') return 20;
    if (type == 'F') return 3000;
    return 75;
}

// [Part 1] Sets the minimum and maximum size bounds (lo and hi) for a given mohalla type.
void getSizeRange(char type, long long &lo, long long &hi) {
    if (type == 'H') { lo = 50; hi = 400; }
    else if (type == 'S') { lo = 200; hi = 1500; }
    else if (type == 'F') { lo = 5; hi = 60; }
    else { lo = 300; hi = 6000; }
}

// [Part 1] Maps a 1..100 roll t to a mohalla type ('H', 'S', 'F', or 'R').
char pickType(long long t) {
    if (t <= 8) return 'H';
    if (t <= 20) return 'S';
    if (t <= 40) return 'F';
    return 'R';
}

// [Part 1] Checks whether a mohalla code (c1, c2, num) already exists in indices [0 .. n - 1].
bool codeExists(const char c1[], const char c2[], const int num[],
                int n, char newC1, char newC2, int newNum) {
    for (int i = 0; i < n; i++) {
        if (c1[i] == newC1 && c2[i] == newC2 && num[i] == newNum) {
            return true;
        }
    }
    return false;
}

// [Part 1] Generates all N mohallas (type, size, unique code, location, and demand) using Part 1 RNG.
void makeMohallas(long long &state, long long id, int n,
                  char mType[], long long mSize[], char L1[], char L2[],
                  int mNum[], int mLR[], int mLC[], long long mDemand[]) {
    startPart(state, id, 1);
    for (int i = 0; i < n; i++) {
        mType[i] = pickType(rnd(state, 1, 100));
        long long lo, hi;
        getSizeRange(mType[i], lo, hi);
        mSize[i] = rnd(state, lo, hi);

        char a, b;
        int num;
        do {
            a = (char)('A' + rnd(state, 0, 25));
            b = (char)('A' + rnd(state, 0, 25));
            num = (int)rnd(state, 100, 999);
        } while (codeExists(L1, L2, mNum, i, a, b, num));

        L1[i] = a; L2[i] = b; mNum[i] = num;
        mLR[i] = (int)rnd(state, 0, 99);
        mLC[i] = (int)rnd(state, 0, 99);
        mDemand[i] = mSize[i] * getRate(mType[i]);
    }
}

// [Part 1] Converts a mohalla type character into its numeric code for Part 1 signature calculation.
int typeToNumber(char ch) {
    if (ch == 'H') return 1;
    if (ch == 'S') return 2;
    if (ch == 'R') return 3;
    return 4;
}

// [Part 1] Adds the 6 ASCII characters of a formatted mohalla code (e.g., "AB-123") into signature S.
void addCodeToSig(long long &S, char a, char b, int num) {
    addSignature(S, (int)a);
    addSignature(S, (int)b);
    addSignature(S, (int)'-');
    addSignature(S, (num / 100) % 10 + '0');
    addSignature(S, (num / 10) % 10 + '0');
    addSignature(S, num % 10 + '0');
}

// [Part 1] Computes and returns the Part 1 signature across all mohallas and total demand D.
long long computeP1Signature(int n, const char mType[], const long long mSize[],
                             const char L1[], const char L2[], const int mNum[],
                             const int mLR[], const int mLC[], const long long mDemand[],
                             long long totalD) {
    long long S = 0;
    for (int i = 0; i < n; i++) {
        addSignature(S, typeToNumber(mType[i]));
        addSignature(S, mSize[i]);
        addCodeToSig(S, L1[i], L2[i], mNum[i]);
        addSignature(S, mLR[i]);
        addSignature(S, mLC[i]);
        addSignature(S, mDemand[i]);
    }
    addSignature(S, totalD);
    return S;
}

// [Part 1] Prints the mohalla table, per-type summaries, total demand D, and P1 signature.
long long printPeople(int n, const char mType[], const long long mSize[],
                      const char L1[], const char L2[], const int mNum[],
                      const int mLR[], const int mLC[], const long long mDemand[]) {
    cout << left << setw(5) << "#" << setw(8) << "Code" << setw(6) << "Type"
         << setw(8) << "Size" << setw(14) << "Demand" << "Location" << endl;

    long long totalD = 0;
    int cH = 0, cS = 0, cR = 0, cF = 0;
    long long sH = 0, sS = 0, sR = 0, sF = 0;

    for (int i = 0; i < n; i++) {
        cout << left << setw(5) << (i + 1) << L1[i] << L2[i] << "-"
             << setw(4) << mNum[i] << setw(6) << mType[i] << setw(8) << mSize[i]
             << setw(14) << mDemand[i] << "(" << mLR[i] << ", " << mLC[i] << ")" << endl;

        totalD += mDemand[i];
        if (mType[i] == 'H') { cH++; sH += mDemand[i]; }
        else if (mType[i] == 'S') { cS++; sS += mDemand[i]; }
        else if (mType[i] == 'R') { cR++; sR += mDemand[i]; }
        else { cF++; sF += mDemand[i]; }
    }

    cout << "H: " << cH << " mohallas, demand " << sH << endl;
    cout << "S: " << cS << " mohallas, demand " << sS << endl;
    cout << "R: " << cR << " mohallas, demand " << sR << endl;
    cout << "F: " << cF << " mohallas, demand " << sF << endl;
    cout << "Total demand D: " << totalD << endl;

    long long sig = computeP1Signature(n, mType, mSize, L1, L2, mNum, mLR, mLC, mDemand, totalD);
    cout << "P1 SIGNATURE = " << sig << endl;
    return sig;
}

// ==========================================
// PART 2: Sharing the Water Fairly
// ==========================================

// [Part 2] Computes available water V = (totalD * pct) / 100 using integer division.
long long computeAvailableWater(long long totalD, long long pct) {
    return (totalD * pct) / 100;
}

// [Part 2] Returns the priority rank of a mohalla type under Policy A (H=1, S=2, R=3, F=4).
int priorityRank(char type) {
    if (type == 'H') return 1;
    if (type == 'S') return 2;
    if (type == 'R') return 3;
    return 4;
}

// [Part 2] Decides whether mohalla idxA is served before idxB under Policy A and parameter VAR.
bool comesBeforePolicyA(int idxA, int idxB, const char mType[],
                        const long long mDemand[], long long var) {
    int rA = priorityRank(mType[idxA]);
    int rB = priorityRank(mType[idxB]);
    if (rA != rB) return rA < rB;

    if (mDemand[idxA] != mDemand[idxB]) {
        if (var == 0) return mDemand[idxA] < mDemand[idxB];
        else return mDemand[idxA] > mDemand[idxB];
    }
    return idxA < idxB;
}

// [Part 2] Sorts mohalla indices into the Policy A serving order using selection sort.
void getPolicyAOrder(int n, const char mType[], const long long mDemand[],
                     long long var, int order[]) {
    for (int i = 0; i < n; i++) order[i] = i;
    for (int i = 0; i < n - 1; i++) {
        int bestPos = i;
        for (int j = i + 1; j < n; j++) {
            if (comesBeforePolicyA(order[j], order[bestPos], mType, mDemand, var)) {
                bestPos = j;
            }
        }
        int temp = order[i];
        order[i] = order[bestPos];
        order[bestPos] = temp;
    }
}

// [Part 2] Allocates available water V greedily along the Policy A serving order.
void runPolicyA(int n, long long V, const int order[],
                const long long mDemand[], long long allocA[]) {
    long long remWater = V;
    for (int i = 0; i < n; i++) allocA[i] = 0;
    for (int pos = 0; pos < n; pos++) {
        int idx = order[pos];
        if (remWater >= mDemand[idx]) {
            allocA[idx] = mDemand[idx];
            remWater -= mDemand[idx];
        } else {
            allocA[idx] = remWater;
            remWater = 0;
        }
    }
}

// [Part 2] Allocates water proportionally using largest remainder (Hamilton method) for Policy B.
void runPolicyB(int n, long long V, long long totalD,
                const long long mDemand[], long long allocB[]) {
    long long rem[MAX_N];
    long long baseSum = 0;

    for (int i = 0; i < n; i++) {
        allocB[i] = (V * mDemand[i]) / totalD;
        rem[i] = (V * mDemand[i]) % totalD;
        baseSum += allocB[i];
    }

    long long left = V - baseSum;
    bool used[MAX_N];
    for (int i = 0; i < n; i++) used[i] = false;

    for (long long extra = 0; extra < left; extra++) {
        int bestIdx = -1;
        for (int i = 0; i < n; i++) {
            if (!used[i]) {
                if (bestIdx == -1 || rem[i] > rem[bestIdx]) {
                    bestIdx = i;
                }
            }
        }
        if (bestIdx != -1) {
            allocB[bestIdx] += 1;
            used[bestIdx] = true;
        }
    }
}

// [Part 2] Computes custom Policy C by redistributing 10% from above-average demand allocations.
void runPolicyC(int n, const long long mDemand[],
                const long long allocB[], long long allocC[]) {
    long long sumD = 0;
    for (int i = 0; i < n; i++) {
        allocC[i] = allocB[i];
        sumD += mDemand[i];
    }
    long long avgD = (n > 0) ? (sumD / n) : 0;

    long long pool = 0;
    for (int i = 0; i < n; i++) {
        if (mDemand[i] > avgD && allocC[i] > 0) {
            long long give = allocC[i] / 10;
            allocC[i] -= give;
            pool += give;
        }
    }

    for (int i = 0; i < n && pool > 0; i++) {
        long long room = mDemand[i] - allocC[i];
        if (room > 0) {
            long long addAmt = (pool < room) ? pool : room;
            allocC[i] += addAmt;
            pool -= addAmt;
        }
    }
}

// [Part 2] Calculates FULL count, ZERO count, MIN%, and AVG% metrics for an allocation policy.
void computeMeasures(int n, const long long mDemand[], const long long alloc[],
                     long long &fullCnt, long long &zeroCnt,
                     long long &minPct, long long &avgPct) {
    fullCnt = 0; zeroCnt = 0;
    long long pctSum = 0;
    bool hasMin = false;
    minPct = 0;

    for (int i = 0; i < n; i++) {
        if (alloc[i] == mDemand[i]) fullCnt++;
        if (alloc[i] == 0) zeroCnt++;

        long long pct = (mDemand[i] > 0) ? ((alloc[i] * 100) / mDemand[i]) : 0;
        if (!hasMin || pct < minPct) {
            minPct = pct;
            hasMin = true;
        }
        pctSum += pct;
    }
    avgPct = (n > 0) ? (pctSum / n) : 0;
}

// [Part 2] Copies mohalla demands into sortedD and sorts them ascending with selection sort.
void copyAndSortDemands(int n, const long long mDemand[], long long sortedD[]) {
    for (int i = 0; i < n; i++) sortedD[i] = mDemand[i];
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (sortedD[j] < sortedD[minIdx]) minIdx = j;
        }
        long long tmp = sortedD[i];
        sortedD[i] = sortedD[minIdx];
        sortedD[minIdx] = tmp;
    }
}

// [Part 2] Counts sorted demands <= X using binary search and records comparison count.
long long binarySearchCount(int n, const long long sortedD[], long long X,
                            long long &comparisons) {
    int lo = 0, hi = n;
    comparisons = 0;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        comparisons++;
        if (sortedD[mid] <= X) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

// [Part 2] Counts sorted demands <= X using linear search and records comparison count.
long long linearSearchCount(int n, const long long sortedD[], long long X,
                           long long &comparisons) {
    int pos = 0;
    comparisons = 0;
    while (pos < n) {
        comparisons++;
        if (sortedD[pos] > X) break;
        else pos = pos + 1;
    }
    return pos;
}

// [Part 2] Computes and returns the Part 2 signature from V, policies A & B, metrics, and searches.
long long computeP2Signature(int n, long long V,
                             const long long allocA[], const long long allocB[],
                             long long fullA, long long zeroA, long long minA, long long avgA,
                             long long fullB, long long zeroB, long long minB, long long avgB,
                             const long long xVals[], const long long ansBin[],
                             const long long cmpBin[], const long long cmpLin[]) {
    long long S = 0;
    addSignature(S, V);
    for (int i = 0; i < n; i++) addSignature(S, allocA[i]);
    for (int i = 0; i < n; i++) addSignature(S, allocB[i]);

    addSignature(S, fullA); addSignature(S, zeroA); addSignature(S, minA); addSignature(S, avgA);
    addSignature(S, fullB); addSignature(S, zeroB); addSignature(S, minB); addSignature(S, avgB);

    for (int k = 0; k < 3; k++) {
        addSignature(S, xVals[k]);
        addSignature(S, ansBin[k]);
        addSignature(S, cmpBin[k]);
        addSignature(S, cmpLin[k]);
    }
    return S;
}

// [Part 2] Runs water allocation policies A, B, C, search benchmarks, prints report, and returns P2 signature.
long long runPart2(int n, long long pct, long long var,
                   const char mType[], const long long mDemand[]) {
    long long totalD = 0;
    for (int i = 0; i < n; i++) totalD += mDemand[i];

    long long V = computeAvailableWater(totalD, pct);
    int order[MAX_N];
    long long allocA[MAX_N], allocB[MAX_N], allocC[MAX_N];

    getPolicyAOrder(n, mType, mDemand, var, order);
    runPolicyA(n, V, order, mDemand, allocA);
    runPolicyB(n, V, totalD, mDemand, allocB);
    runPolicyC(n, mDemand, allocB, allocC);

    long long fullA, zeroA, minA, avgA, fullB, zeroB, minB, avgB, fullC, zeroC, minC, avgC;
    computeMeasures(n, mDemand, allocA, fullA, zeroA, minA, avgA);
    computeMeasures(n, mDemand, allocB, fullB, zeroB, minB, avgB);
    computeMeasures(n, mDemand, allocC, fullC, zeroC, minC, avgC);

    long long sortedD[MAX_N];
    copyAndSortDemands(n, mDemand, sortedD);

    long long xVals[3] = { (n > 0) ? (V / n) : 0, 50000, 250000 };
    long long ansBin[3], ansLin[3], cmpBin[3], cmpLin[3];
    for (int k = 0; k < 3; k++) {
        ansBin[k] = binarySearchCount(n, sortedD, xVals[k], cmpBin[k]);
        ansLin[k] = linearSearchCount(n, sortedD, xVals[k], cmpLin[k]);
    }

    cout << "V = " << V << endl;
    cout << "Policy A order:";
    for (int i = 0; i < n; i++) cout << " " << (order[i] + 1);
    cout << endl;

    cout << left << setw(5) << "#" << setw(14) << "Demand"
         << setw(14) << "Policy A" << setw(14) << "Policy B" << "Policy C" << endl;
    for (int i = 0; i < n; i++) {
        cout << left << setw(5) << (i + 1) << setw(14) << mDemand[i]
             << setw(14) << allocA[i] << setw(14) << allocB[i] << allocC[i] << endl;
    }

    cout << "A: FULL " << fullA << ", ZERO " << zeroA << ", MIN% " << minA << ", AVG% " << avgA << endl;
    cout << "B: FULL " << fullB << ", ZERO " << zeroB << ", MIN% " << minB << ", AVG% " << avgB << endl;
    cout << "C: FULL " << fullC << ", ZERO " << zeroC << ", MIN% " << minC << ", AVG% " << avgC << endl;

    for (int k = 0; k < 3; k++) {
        cout << "X" << (k + 1) << " = " << xVals[k]
             << ": answer " << ansBin[k] << " (linear " << ansLin[k] << "), binary "
             << cmpBin[k] << " comparisons, linear " << cmpLin[k] << " comparisons" << endl;
    }

    long long sig = computeP2Signature(n, V, allocA, allocB, fullA, zeroA, minA, avgA,
                                       fullB, zeroB, minB, avgB, xVals, ansBin, cmpBin, cmpLin);
    cout << "P2 SIGNATURE = " << sig << endl;
    return sig;
}

// ==========================================
// PART 3: The Emergency Tanker
// ==========================================

// [Part 3] Generates M emergency tanker requests (size and priority) using the Part 3 RNG stream.
void generateRequests(long long &state, long long id, int m,
                      long long reqSize[], int reqPrio[]) {
    startPart(state, id, 3);
    for (int j = 0; j < m; j++) {
        reqSize[j] = rnd(state, 10, 90) * 100;
        reqPrio[j] = (int)rnd(state, 1, 9);
    }
}

// [Part 3] Builds suffix priority sums remPrio[idx] for branch-and-bound pruning in Version 3.
void buildRemPrio(int m, const int reqPrio[], int remPrio[]) {
    remPrio[m] = 0;
    for (int j = m - 1; j >= 0; j--) {
        remPrio[j] = remPrio[j + 1] + reqPrio[j];
    }
}

// [Part 3] Returns true if (prio, litres) beats (bestPrio, bestLitres) by higher priority or fewer litres.
bool isStrictlyBetter(int prio, long long litres, int bestPrio, long long bestLitres) {
    if (prio != bestPrio) return prio > bestPrio;
    return litres < bestLitres;
}

// [Part 3] Recursively searches request subsets under capacity Q for search versions 1, 2, and 3.
void searchTanker(int idx, int m, long long Q, int version,
                  const long long reqSize[], const int reqPrio[],
                  const int remPrio[], bool curPick[], bool bestPick[],
                  long long curLitres, int curPrio,
                  long long &bestLitres, int &bestPrio, long long &calls) {
    calls++;

    if (version == 3 && (curPrio + remPrio[idx]) < bestPrio) {
        return;
    }

    if (idx == m) {
        if (curLitres <= Q && isStrictlyBetter(curPrio, curLitres, bestPrio, bestLitres)) {
            bestPrio = curPrio;
            bestLitres = curLitres;
            for (int j = 0; j < m; j++) bestPick[j] = curPick[j];
        }
        return;
    }

    if (version == 1 || (curLitres + reqSize[idx] <= Q)) {
        curPick[idx] = true;
        searchTanker(idx + 1, m, Q, version, reqSize, reqPrio, remPrio,
                     curPick, bestPick, curLitres + reqSize[idx],
                     curPrio + reqPrio[idx], bestLitres, bestPrio, calls);
    }

    curPick[idx] = false;
    searchTanker(idx + 1, m, Q, version, reqSize, reqPrio, remPrio,
                 curPick, bestPick, curLitres, curPrio,
                 bestLitres, bestPrio, calls);
}

// [Part 3] Resets state and executes a single tanker search version on the first m requests.
void runOneTankerVersion(int m, long long Q, int version,
                         const long long reqSize[], const int reqPrio[],
                         const int remPrio[], bool bestPick[],
                         long long &bestLitres, int &bestPrio, long long &calls) {
    bool curPick[MAX_M];
    for (int j = 0; j < m; j++) {
        curPick[j] = false;
        bestPick[j] = false;
    }
    bestPrio = 0; bestLitres = 0; calls = 0;

    searchTanker(0, m, Q, version, reqSize, reqPrio, remPrio,
                 curPick, bestPick, 0, 0, bestLitres, bestPrio, calls);
}

// [Part 3] Checks whether two boolean selection arrays select the exact same requests.
bool sameSelection(int m, const bool a[], const bool b[]) {
    for (int j = 0; j < m; j++) {
        if (a[j] != b[j]) return false;
    }
    return true;
}

// [Part 3] Computes and returns the Part 3 signature from requests, optimal pick, call counts, and small test.
long long computeP3Signature(int m, const long long reqSize[], const int reqPrio[],
                             const bool bestPick[], int bestPrio, long long bestLitres,
                             long long calls1, long long calls2, long long calls3,
                             long long Q4, const bool smallPick[],
                             int smallPrio, long long smallLitres, long long smallCalls) {
    long long S = 0;
    for (int j = 0; j < m; j++) {
        addSignature(S, reqSize[j]);
        addSignature(S, reqPrio[j]);
    }
    for (int j = 0; j < m; j++) {
        if (bestPick[j]) addSignature(S, j + 1);
    }
    addSignature(S, bestPrio);
    addSignature(S, bestLitres);
    addSignature(S, calls1);
    addSignature(S, calls2);
    addSignature(S, calls3);
    addSignature(S, Q4);

    for (int j = 0; j < 4; j++) {
        if (smallPick[j]) addSignature(S, j + 1);
    }
    addSignature(S, smallPrio);
    addSignature(S, smallLitres);
    addSignature(S, smallCalls);
    return S;
}

// [Part 3] Runs tanker search versions 1..3 and the 4-item subproblem, prints report, and returns P3 signature.
long long runPart3(long long &state, long long id, int m, long long Q) {
    long long reqSize[MAX_M];
    int reqPrio[MAX_M], remPrio[MAX_M];
    generateRequests(state, id, m, reqSize, reqPrio);
    buildRemPrio(m, reqPrio, remPrio);

    bool pick1[MAX_M], pick2[MAX_M], pick3[MAX_M];
    long long lit1, lit2, lit3, calls1, calls2, calls3;
    int prio1, prio2, prio3;

    runOneTankerVersion(m, Q, 1, reqSize, reqPrio, remPrio, pick1, lit1, prio1, calls1);
    runOneTankerVersion(m, Q, 2, reqSize, reqPrio, remPrio, pick2, lit2, prio2, calls2);
    runOneTankerVersion(m, Q, 3, reqSize, reqPrio, remPrio, pick3, lit3, prio3, calls3);

    bool allSame = sameSelection(m, pick1, pick2) && sameSelection(m, pick2, pick3)
                   && (lit1 == lit2) && (lit2 == lit3) && (prio1 == prio2) && (prio2 == prio3);

    long long Q4 = (reqSize[0] + reqSize[1] + reqSize[2] + reqSize[3]) / 2;
    int remPrio4[MAX_M];
    buildRemPrio(4, reqPrio, remPrio4);
    bool smallPick[MAX_M];
    long long smallLitres = 0, smallCalls = 0;
    int smallPrio = 0;
    runOneTankerVersion(4, Q4, 2, reqSize, reqPrio, remPrio4,
                        smallPick, smallLitres, smallPrio, smallCalls);

    cout << left << setw(5) << "#" << setw(12) << "Litres" << "Priority" << endl;
    for (int j = 0; j < m; j++) {
        cout << left << setw(5) << (j + 1) << setw(12) << reqSize[j] << reqPrio[j] << endl;
    }

    cout << "Best group:";
    for (int j = 0; j < m; j++) {
        if (pick1[j]) cout << " " << (j + 1);
    }
    cout << " (" << lit1 << " litres, priority " << prio1 << ")" << endl;

    cout << "Calls: Version 1 = " << calls1
         << ", Version 2 = " << calls2
         << ", Version 3 = " << calls3 << endl;
    cout << "SAME ANSWER IN ALL VERSIONS: " << (allSame ? "YES" : "NO") << endl;

    cout << "Small test: Q4 = " << Q4 << ", best group:";
    for (int j = 0; j < 4; j++) {
        if (smallPick[j]) cout << " " << (j + 1);
    }
    cout << " (" << smallLitres << " litres, priority " << smallPrio
         << "), " << smallCalls << " calls" << endl;

    long long sig = computeP3Signature(m, reqSize, reqPrio, pick1, prio1, lit1,
                                       calls1, calls2, calls3, Q4,
                                       smallPick, smallPrio, smallLitres, smallCalls);
    cout << "P3 SIGNATURE = " << sig << endl;
    return sig;
}

// ==========================================
// PART 4: Map the Valley
// ==========================================

// [Part 4] Computes integer absolute value without relying on <cmath>.
int myAbs(int x) {
    return (x < 0) ? -x : x;
}

// [Part 4] Smooths elevation grid h over SM passes using neighbor averaging and a temporary grid.
void smoothMap(int R, int C, int SM, long long h[][MAX_C]) {
    long long tmp[MAX_R][MAX_C];
    int dr[4] = { -1, 0, 1, 0 };
    int dc[4] = { 0, 1, 0, -1 };

    for (int round = 0; round < SM; round++) {
        for (int i = 0; i < R; i++) {
            for (int j = 0; j < C; j++) {
                long long sum = h[i][j];
                int cnt = 1;
                for (int d = 0; d < 4; d++) {
                    int ni = i + dr[d];
                    int nj = j + dc[d];
                    if (ni >= 0 && ni < R && nj >= 0 && nj < C) {
                        sum += h[ni][nj];
                        cnt++;
                    }
                }
                tmp[i][j] = sum / cnt;
            }
        }
        for (int i = 0; i < R; i++) {
            for (int j = 0; j < C; j++) {
                h[i][j] = tmp[i][j];
            }
        }
    }
}

// [Part 4] Generates valley elevations, smoothing, bowl slope, wells, rocks, and rainfall in exact order.
void buildValleyMap(long long &state, long long id, int R, int C, int SM,
                    int KW, int KB, long long h[][MAX_C],
                    bool isWell[][MAX_C], bool isRock[][MAX_C],
                    long long rain[][MAX_C]) {
    startPart(state, id, 4);

    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            h[i][j] = rnd(state, 0, 499);
            isWell[i][j] = false;
            isRock[i][j] = false;
            rain[i][j] = 0;
        }
    }

    smoothMap(R, C, SM, h);

    int cr = (int)rnd(state, 0, R - 1);
    int cc = (int)rnd(state, 0, C - 1);
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            h[i][j] += 12 * (myAbs(i - cr) + myAbs(j - cc));
        }
    }

    for (int w = 0; w < KW; w++) {
        int r, c;
        do {
            r = (int)rnd(state, 0, R - 1);
            c = (int)rnd(state, 0, C - 1);
        } while (isWell[r][c] || isRock[r][c]);
        isWell[r][c] = true;
    }

    for (int b = 0; b < KB; b++) {
        int r, c;
        do {
            r = (int)rnd(state, 0, R - 1);
            c = (int)rnd(state, 0, C - 1);
        } while (isWell[r][c] || isRock[r][c]);
        isRock[r][c] = true;
    }

    int sr = (int)rnd(state, 0, R - 1);
    int sc = (int)rnd(state, 0, C - 1);
    long long P = rnd(state, 60, 120);
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            long long amt = P - 6 * (myAbs(i - sr) + myAbs(j - sc));
            rain[i][j] = (amt < 0 || isRock[i][j]) ? 0 : amt;
        }
    }
}

// [Part 4] Finds the flow arrow and next downhill cell (nextR, nextC) following direction priority DIR.
char getFlowDirection(int r, int c, int R, int C, int DIR,
                      const long long h[][MAX_C], const bool isWell[][MAX_C],
                      const bool isRock[][MAX_C], int &nextR, int &nextC) {
    nextR = r;
    nextC = c;
    if (isRock[r][c]) return '#';
    if (isWell[r][c]) return 'w';

    const char dirLetters[8][5] = {
        "NESW", "ESWN", "SWNE", "WNES", "NWSE", "WSEN", "SENW", "ENWS"
    };

    long long bestH = h[r][c];
    char arrow = 'o';

    for (int k = 0; k < 4; k++) {
        char d = dirLetters[DIR][k];
        int nr = r, nc = c;
        char sym = 'o';
        if (d == 'N') { nr = r - 1; sym = '^'; }
        else if (d == 'E') { nc = c + 1; sym = '>'; }
        else if (d == 'S') { nr = r + 1; sym = 'v'; }
        else if (d == 'W') { nc = c - 1; sym = '<'; }

        if (nr >= 0 && nr < R && nc >= 0 && nc < C && !isRock[nr][nc]) {
            if (h[nr][nc] < bestH) {
                bestH = h[nr][nc];
                nextR = nr;
                nextC = nc;
                arrow = sym;
            }
        }
    }
    return arrow;
}

// [Part 4] Recursively resolves the terminal sink of cell (r, c) WITH memoization caching.
void findSinkMemo(int r, int c, int R, int C, int DIR,
                  const long long h[][MAX_C], const bool isWell[][MAX_C],
                  const bool isRock[][MAX_C], int memoR[][MAX_C],
                  int memoC[][MAX_C], int &sinkR, int &sinkC, long long &calls) {
    calls++;
    if (memoR[r][c] != -1) {
        sinkR = memoR[r][c];
        sinkC = memoC[r][c];
        return;
    }

    int nr, nc;
    char arrow = getFlowDirection(r, c, R, C, DIR, h, isWell, isRock, nr, nc);
    if (arrow == 'o' || arrow == 'w') {
        sinkR = r;
        sinkC = c;
    } else {
        findSinkMemo(nr, nc, R, C, DIR, h, isWell, isRock,
                     memoR, memoC, sinkR, sinkC, calls);
    }
    memoR[r][c] = sinkR;
    memoC[r][c] = sinkC;
    }

// [Part 4] Recursively resolves the terminal sink of cell (r, c) WITHOUT memoization to count calls.
void findSinkNoMemo(int r, int c, int R, int C, int DIR,
                    const long long h[][MAX_C], const bool isWell[][MAX_C],
                    const bool isRock[][MAX_C], int &sinkR, int &sinkC,
                    long long &calls) {
    calls++;
    int nr, nc;
    char arrow = getFlowDirection(r, c, R, C, DIR, h, isWell, isRock, nr, nc);
    if (arrow == 'o' || arrow == 'w') {
        sinkR = r;
        sinkC = c;
        return;
    }
    findSinkNoMemo(nr, nc, R, C, DIR, h, isWell, isRock, sinkR, sinkC, calls);
}

// [Part 4] Sorts unique sinks, assigns basin labels A..Z/a..z, and computes basinMap, cell counts, and water.
int buildBasins(int R, int C, const long long h[][MAX_C], const bool isRock[][MAX_C],
                const long long rain[][MAX_C], const int memoR[][MAX_C],
                const int memoC[][MAX_C], char basinMap[][MAX_C],
                char basinName[], int sinkRow[], int sinkCol[],
                long long sinkHeight[], int basinCells[], long long basinWater[]) {
    int count = 0;

    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (isRock[i][j]) continue;
            int sr = memoR[i][j];
            int sc = memoC[i][j];
            int idx = -1;
            for (int b = 0; b < count; b++) {
                if (sinkRow[b] == sr && sinkCol[b] == sc) {
                    idx = b;
                    break;
                }
            }
            if (idx == -1) {
                sinkRow[count] = sr;
                sinkCol[count] = sc;
                sinkHeight[count] = h[sr][sc];
                basinCells[count] = 0;
                basinWater[count] = 0;
                count++;
            }
        }
    }

    for (int i = 0; i < count - 1; i++) {
        int best = i;
        for (int j = i + 1; j < count; j++) {
            bool smaller = false;
            if (sinkHeight[j] != sinkHeight[best]) smaller = sinkHeight[j] < sinkHeight[best];
            else if (sinkRow[j] != sinkRow[best]) smaller = sinkRow[j] < sinkRow[best];
            else smaller = sinkCol[j] < sinkCol[best];
            if (smaller) best = j;
        }
        int tr = sinkRow[i]; sinkRow[i] = sinkRow[best]; sinkRow[best] = tr;
        int tc = sinkCol[i]; sinkCol[i] = sinkCol[best]; sinkCol[best] = tc;
        long long th = sinkHeight[i]; sinkHeight[i] = sinkHeight[best]; sinkHeight[best] = th;
    }

    for (int b = 0; b < count; b++) {
        basinName[b] = (b < 26) ? (char)('A' + b) : (char)('a' + (b - 26));
    }

    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (isRock[i][j]) {
                basinMap[i][j] = '#';
                continue;
            }
            int sr = memoR[i][j];
            int sc = memoC[i][j];
            for (int b = 0; b < count; b++) {
                if (sinkRow[b] == sr && sinkCol[b] == sc) {
                    basinMap[i][j] = basinName[b];
                    basinCells[b]++;
                    basinWater[b] += rain[i][j] * 200;
                    break;
                }
            }
        }
    }
    return count;
}

// [Part 4] Computes and returns the Part 4 signature from heights, basin map, basins, and call counts.
long long computeP4Signature(int R, int C, const long long h[][MAX_C],
                             const char basinMap[][MAX_C], int numBasins,
                             const int sinkRow[], const int sinkCol[],
                             const int basinCells[], const long long basinWater[],
                             long long callsMemo, long long callsNoMemo) {
    long long S = 0;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            addSignature(S, h[i][j]);
        }
    }
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            addSignature(S, (int)basinMap[i][j]);
        }
    }
    for (int b = 0; b < numBasins; b++) {
        addSignature(S, sinkRow[b]);
        addSignature(S, sinkCol[b]);
        addSignature(S, basinCells[b]);
        addSignature(S, basinWater[b]);
    }
    addSignature(S, callsMemo);
    addSignature(S, callsNoMemo);
    return S;
}

// [Part 4] Solves flow and basins, prints flow/basin maps, basin table, call counts, and P4 signature.
long long analyzeAndPrintMap(int R, int C, int DIR, const long long h[][MAX_C],
                             const bool isWell[][MAX_C], const bool isRock[][MAX_C],
                             const long long rain[][MAX_C], char basinMap[][MAX_C],
                             long long basinWater[], int &numBasins,
                             long long &callsMemo, long long &callsNoMemo) {
    int memoR[MAX_R][MAX_C], memoC[MAX_R][MAX_C];
    char flowMap[MAX_R][MAX_C];
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            memoR[i][j] = -1;
            memoC[i][j] = -1;
            int nr, nc;
            flowMap[i][j] = getFlowDirection(i, j, R, C, DIR, h, isWell, isRock, nr, nc);
        }
    }

    callsMemo = 0;
    callsNoMemo = 0;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (!isRock[i][j]) {
                int sr, sc;
                findSinkMemo(i, j, R, C, DIR, h, isWell, isRock, memoR, memoC, sr, sc, callsMemo);
                findSinkNoMemo(i, j, R, C, DIR, h, isWell, isRock, sr, sc, callsNoMemo);
            }
        }
    }

    char basinName[MAX_BASINS];
    int sinkRow[MAX_BASINS], sinkCol[MAX_BASINS], basinCells[MAX_BASINS];
    long long sinkHeight[MAX_BASINS];
    numBasins = buildBasins(R, C, h, isRock, rain, memoR, memoC, basinMap,
                            basinName, sinkRow, sinkCol, sinkHeight, basinCells, basinWater);

    cout << "Flow Map:" << endl;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << flowMap[i][j];
        cout << endl;
    }

    cout << "Basin Map:" << endl;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << basinMap[i][j];
        cout << endl;
    }

    cout << left << setw(6) << "Basin" << setw(10) << "Sink"
         << setw(10) << "Height" << setw(10) << "Type"
         << setw(8) << "Cells" << "Water (L)" << endl;
    for (int b = 0; b < numBasins; b++) {
        cout << left << setw(6) << basinName[b]
             << "(" << sinkRow[b] << "," << sinkCol[b] << ")" << setw(4) << ""
             << setw(10) << sinkHeight[b]
             << setw(10) << (isWell[sinkRow[b]][sinkCol[b]] ? "WELL" : "NATURAL")
             << setw(8) << basinCells[b] << basinWater[b] << endl;
    }
    cout << "Calls: " << callsMemo << " with memory, " << callsNoMemo << " without" << endl;

    long long sig = computeP4Signature(R, C, h, basinMap, numBasins, sinkRow, sinkCol,
                                       basinCells, basinWater, callsMemo, callsNoMemo);
    cout << "P4 SIGNATURE = " << sig << endl;
    return sig;
}

// [Part 4] Builds the valley map, prints the height grid, runs analysis, and returns P4 signature.
long long runPart4(long long &state, long long id, int R, int C, int SM,
                   int DIR, int KW, int KB, char basinMap[][MAX_C],
                   long long basinWater[], int &numBasins) {
    long long h[MAX_R][MAX_C], rain[MAX_R][MAX_C];
    bool isWell[MAX_R][MAX_C], isRock[MAX_R][MAX_C];
    buildValleyMap(state, id, R, C, SM, KW, KB, h, isWell, isRock, rain);

    cout << "Height Map:" << endl;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << setw(5) << h[i][j];
        cout << endl;
    }

    long long callsMemo = 0, callsNoMemo = 0;
    return analyzeAndPrintMap(R, C, DIR, h, isWell, isRock, rain,
                              basinMap, basinWater, numBasins, callsMemo, callsNoMemo);
}

// ==========================================
// PART 5: Connect the Reservoirs
// ==========================================

// [Part 5] Approximates the square root of a non-negative integer using Newton's method.
double mySqrt(long long val) {
    if (val <= 0) return 0.0;
    double g = (double)val;
    for (int i = 0; i < 60; i++) {
        g = 0.5 * (g + (double)val / g);
    }
    return g;
}

// [Part 5] Generates reservoir coordinates, pipe costs, K blocked draws, and landslide pair (lu, lv).
void buildPipeNetwork(long long &state, long long id, int NR, int K,
                      int rx[], int ry[], long long cost[][MAX_NR],
                      bool blocked[][MAX_NR], int &lu, int &lv) {
    startPart(state, id, 5);

    for (int i = 0; i < NR; i++) {
        rx[i] = (int)rnd(state, 0, 99);
        ry[i] = (int)rnd(state, 0, 99);
        for (int j = 0; j < NR; j++) {
            cost[i][j] = 0;
            blocked[i][j] = false;
        }
    }

    for (int i = 0; i < NR - 1; i++) {
        for (int j = i + 1; j < NR; j++) {
            long long noise = rnd(state, -3, 3);
            long long dx = rx[i] - rx[j];
            long long dy = ry[i] - ry[j];
            double d = mySqrt(dx * dx + dy * dy);
            long long c = (long long)(2.5 * d + 0.5) + noise;
            if (c < 5) c = 5;
            cost[i][j] = c;
            cost[j][i] = c;
        }
    }

    for (int step = 0; step < K; step++) {
        int u = (int)rnd(state, 1, NR) - 1;
        int v = (int)rnd(state, 1, NR) - 1;
        if (u != v) {
            blocked[u][v] = true;
            blocked[v][u] = true;
        }
    }

    lu = (int)rnd(state, 1, NR) - 1;
    do {
        lv = (int)rnd(state, 1, NR) - 1;
    } while (lv == lu);
}

// [Part 5] Finds the representative component root of node x in the DSU array.
int findComp(int comp[], int x) {
    while (comp[x] != x) {
        x = comp[x];
    }
    return x;
}

// [Part 5] Sorts selected MST edges lexicographically by endpoint u ascending, then v ascending.
void sortEdgesByEndpoints(int count, int edgeU[], int edgeV[], long long edgeW[]) {
    for (int i = 0; i < count - 1; i++) {
        int best = i;
        for (int j = i + 1; j < count; j++) {
            if (edgeU[j] < edgeU[best] || (edgeU[j] == edgeU[best] && edgeV[j] < edgeV[best])) {
                best = j;
            }
        }
        int tu = edgeU[i]; edgeU[i] = edgeU[best]; edgeU[best] = tu;
        int tv = edgeV[i]; edgeV[i] = edgeV[best]; edgeV[best] = tv;
        long long tw = edgeW[i]; edgeW[i] = edgeW[best]; edgeW[best] = tw;
    }
}

// [Part 5] Computes the Minimum Spanning Tree over active pipes using Kruskal's algorithm (-1 if disconnected).
long long solveMST(int NR, const long long cost[][MAX_NR], const bool blocked[][MAX_NR],
                   int mstU[], int mstV[], long long mstW[], int &mstCount) {
    int candU[MAX_EDGES], candV[MAX_EDGES];
    long long candW[MAX_EDGES];
    int candCount = 0;

    for (int i = 0; i < NR - 1; i++) {
        for (int j = i + 1; j < NR; j++) {
            if (!blocked[i][j]) {
                candU[candCount] = i;
                candV[candCount] = j;
                candW[candCount] = cost[i][j];
                candCount++;
            }
        }
    }

    for (int i = 0; i < candCount - 1; i++) {
        int best = i;
        for (int j = i + 1; j < candCount; j++) {
            bool smaller = false;
            if (candW[j] != candW[best]) smaller = candW[j] < candW[best];
            else if (candU[j] != candU[best]) smaller = candU[j] < candU[best];
            else smaller = candV[j] < candV[best];
            if (smaller) best = j;
        }
        int tu = candU[i]; candU[i] = candU[best]; candU[best] = tu;
        int tv = candV[i]; candV[i] = candV[best]; candV[best] = tv;
        long long tw = candW[i]; candW[i] = candW[best]; candW[best] = tw;
    }

    int comp[MAX_NR];
    for (int i = 0; i < NR; i++) comp[i] = i;

    mstCount = 0;
    long long totalCost = 0;
    for (int e = 0; e < candCount && mstCount < NR - 1; e++) {
        int r1 = findComp(comp, candU[e]);
        int r2 = findComp(comp, candV[e]);
        if (r1 != r2) {
            comp[r2] = r1;
            mstU[mstCount] = candU[e];
            mstV[mstCount] = candV[e];
            mstW[mstCount] = candW[e];
            mstCount++;
            totalCost += candW[e];
        }
    }

    if (mstCount < NR - 1) return -1;
    sortEdgesByEndpoints(mstCount, mstU, mstV, mstW);
    return totalCost;
}

// [Part 5] Finds the best single blocked pipe (cost <= budget) to reopen after a landslide to minimize MST cost.
long long solveBudgetRepair(int NR, const long long cost[][MAX_NR],
                            bool landBlocked[][MAX_NR], long long budget,
                            int &bestRepU, int &bestRepV) {
    bestRepU = -1;
    bestRepV = -1;
    long long bestCost = -1;

    int tmpU[MAX_NR], tmpV[MAX_NR], tmpCnt = 0;
    long long tmpW[MAX_NR];

    for (int i = 0; i < NR - 1; i++) {
        for (int j = i + 1; j < NR; j++) {
            if (landBlocked[i][j] && cost[i][j] <= budget) {
                landBlocked[i][j] = false;
                landBlocked[j][i] = false;

                long long c = solveMST(NR, cost, landBlocked, tmpU, tmpV, tmpW, tmpCnt);
                if (c != -1 && (bestCost == -1 || c < bestCost)) {
                    bestCost = c;
                    bestRepU = i;
                    bestRepV = j;
                }

                landBlocked[i][j] = true;
                landBlocked[j][i] = true;
            }
        }
    }
    return bestCost;
}

// [Part 5] Computes and returns the Part 5 signature across reservoirs, original MST, landslide MST, and repair.
long long computeP5Signature(int NR, const int rx[], const int ry[],
                             long long c1, int cnt1, const int u1[], const int v1[], const long long w1[],
                             int lu, int lv, long long c2, int cnt2, const int u2[], const int v2[], const long long w2[],
                             int repU, int repV, long long c3) {
    long long S = 0;
    for (int i = 0; i < NR; i++) {
        addSignature(S, rx[i]);
        addSignature(S, ry[i]);
    }
    addSignature(S, c1);
    if (c1 != -1) {
        for (int e = 0; e < cnt1; e++) {
            addSignature(S, u1[e] + 1);
            addSignature(S, v1[e] + 1);
            addSignature(S, w1[e]);
        }
    }
    addSignature(S, lu + 1);
    addSignature(S, lv + 1);
    addSignature(S, c2);
    if (c2 != -1) {
        for (int e = 0; e < cnt2; e++) {
            addSignature(S, u2[e] + 1);
            addSignature(S, v2[e] + 1);
            addSignature(S, w2[e]);
        }
    }
    addSignature(S, (repU == -1) ? 0 : (repU + 1));
    addSignature(S, (repV == -1) ? 0 : (repV + 1));
    addSignature(S, c3);
    return S;
}

// [Part 5] Prints a labeled MST summary and its sorted pipe list (or DISCONNECTED).
void printMSTReport(const char label[], long long totalCost, int cnt,
                    const int u[], const int v[], const long long w[]) {
    cout << label << ": ";
    if (totalCost == -1) {
        cout << "DISCONNECTED" << endl;
        return;
    }
    cout << "total cost = " << totalCost << endl;
    for (int e = 0; e < cnt; e++) {
        cout << "  " << (u[e] + 1) << " - " << (v[e] + 1)
             << " (cost " << w[e] << ")" << endl;
    }
}

// [Part 5] Builds the pipe network, evaluates original, landslide, and repaired MSTs, and returns P5 signature.
long long runPart5(long long &state, long long id, int NR, int K, long long budget) {
    int rx[MAX_NR], ry[MAX_NR], lu = 0, lv = 0;
    long long cost[MAX_NR][MAX_NR];
    bool blocked[MAX_NR][MAX_NR], landBlocked[MAX_NR][MAX_NR];

    buildPipeNetwork(state, id, NR, K, rx, ry, cost, blocked, lu, lv);

    cout << "Reservoirs:" << endl;
    for (int i = 0; i < NR; i++) {
        cout << "  R" << (i + 1) << ": (" << rx[i] << ", " << ry[i] << ")" << endl;
    }

    int u1[MAX_NR], v1[MAX_NR], cnt1 = 0;
    long long w1[MAX_NR];
    long long c1 = solveMST(NR, cost, blocked, u1, v1, w1, cnt1);
    printMSTReport("Original MST", c1, cnt1, u1, v1, w1);

    for (int i = 0; i < NR; i++) {
        for (int j = 0; j < NR; j++) {
            landBlocked[i][j] = blocked[i][j];
        }
    }
    landBlocked[lu][lv] = true;
    landBlocked[lv][lu] = true;

    cout << "Landslide blocks pipe: " << (lu + 1) << " - " << (lv + 1) << endl;
    int u2[MAX_NR], v2[MAX_NR], cnt2 = 0;
    long long w2[MAX_NR];
    long long c2 = solveMST(NR, cost, landBlocked, u2, v2, w2, cnt2);
    printMSTReport("Landslide MST", c2, cnt2, u2, v2, w2);

    if (c1 != -1 && c2 != -1) {
        cout << "Cost increase after landslide: " << (c2 - c1) << endl;
    }

    int repU = -1, repV = -1;
    long long c3 = solveBudgetRepair(NR, cost, landBlocked, budget, repU, repV);
    cout << "Emergency Repair (budget = " << budget << "): ";
    if (c3 == -1) {
        cout << "NO VALID REPAIR" << endl;
    } else {
        cout << "reopen " << (repU + 1) << " - " << (repV + 1)
             << " (pipe cost " << cost[repU][repV]
             << "), repaired MST cost = " << c3 << endl;
    }

    long long sig = computeP5Signature(NR, rx, ry, c1, cnt1, u1, v1, w1,
                                       lu, lv, c2, cnt2, u2, v2, w2, repU, repV, c3);
    cout << "P5 SIGNATURE = " << sig << endl;
    return sig;
}

// ==========================================
// PART 6: Report & Command Loop
// ==========================================

// [Part 6] Returns the basin character at (r, c), '#' for rock, or '?' if out of bounds.
char getMohallaBasinChar(int r, int c, int R, int C, const char basinMap[][MAX_C]) {
    if (r < 0 || r >= R || c < 0 || c >= C) {
        return '?';
    }
    return basinMap[r][c];
}

// [Part 6] Sums total water in litres across all identified valley basins.
long long getTotalValleyWater(int numBasins, const long long basinWater[]) {
    long long totalW = 0;
    for (int b = 0; b < numBasins; b++) {
        totalW += basinWater[b];
    }
    return totalW;
}

// [Part 6] Computes and returns the Part 6 signature from P0..P5, mohalla basin mappings, and total water.
long long computeP6Signature(long long p0, long long p1, long long p2,
                             long long p3, long long p4, long long p5,
                             int n, const int mLR[], const int mLC[],
                             int R, int C, const char basinMap[][MAX_C],
                             long long totalBasinWater) {
    long long S = 0;
    addSignature(S, p0);
    addSignature(S, p1);
    addSignature(S, p2);
    addSignature(S, p3);
    addSignature(S, p4);
    addSignature(S, p5);

    for (int i = 0; i < n; i++) {
        char ch = getMohallaBasinChar(mLR[i], mLC[i], R, C, basinMap);
        int sigVal = (ch == '?') ? 0 : (int)ch;
        addSignature(S, sigVal);
    }
    addSignature(S, totalBasinWater);
    return S;
}

// [Part 6] Prints a single mohalla's details and basin status inside the valley report table.
void printReportMohallaRow(int idx, char a, char b, int num, char type,
                           int lr, int lc, long long demand, char bChar) {
    cout << left << setw(5) << (idx + 1)
         << a << b << "-" << setw(4) << num
         << setw(6) << type
         << "(" << lr << "," << lc << ")" << setw(5) << ""
         << setw(14) << demand;

    if (bChar == '#') cout << "ROCK" << endl;
    else if (bChar == '?') cout << "OUT_OF_BOUNDS" << endl;
    else cout << "Basin " << bChar << endl;
}

// [Part 6] Prints the integrated valley-mohalla report and computes/returns P6 SIGNATURE.
long long runReport(int n, const char mType[], const char L1[], const char L2[],
                    const int mNum[], const int mLR[], const int mLC[],
                    const long long mDemand[], int R, int C,
                    const char basinMap[][MAX_C], int numBasins,
                    const long long basinWater[],
                    long long p0, long long p1, long long p2,
                    long long p3, long long p4, long long p5) {
    cout << "=== KAREZ-26 VALLEY REPORT ===" << endl;
    cout << left << setw(5) << "#" << setw(8) << "Code" << setw(6) << "Type"
         << setw(11) << "Loc" << setw(14) << "Demand" << "Basin" << endl;

    for (int i = 0; i < n; i++) {
        char bChar = getMohallaBasinChar(mLR[i], mLC[i], R, C, basinMap);
        printReportMohallaRow(i, L1[i], L2[i], mNum[i], mType[i],
                              mLR[i], mLC[i], mDemand[i], bChar);
    }

    long long totalW = getTotalValleyWater(numBasins, basinWater);
    long long sig = computeP6Signature(p0, p1, p2, p3, p4, p5, n, mLR, mLC,
                                       R, C, basinMap, totalW);
    cout << "Total basins: " << numBasins << ", total valley water: " << totalW << " L" << endl;
    cout << "P6 SIGNATURE = " << sig << endl;
    return sig;
}

// [Part 6] Reads a custom r x c height grid for TESTMAP and runs flow/basin analysis.
void handleTestMapCommand(int DIR) {
    int r = 0, c = 0;
    if (!(cin >> r >> c) || r <= 0 || r > MAX_R || c <= 0 || c > MAX_C) return;

    long long h[MAX_R][MAX_C], rain[MAX_R][MAX_C], bWater[MAX_BASINS];
    bool isWell[MAX_R][MAX_C], isRock[MAX_R][MAX_C];
    char bMap[MAX_R][MAX_C];

    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            cin >> h[i][j];
            isWell[i][j] = false;
            isRock[i][j] = false;
            rain[i][j] = 0;
        }
    }

    int nBasins = 0;
    long long cMemo = 0, cNoMemo = 0;
    analyzeAndPrintMap(r, c, DIR, h, isWell, isRock, rain,
                       bMap, bWater, nBasins, cMemo, cNoMemo);
}

// [Part 6] Compares two null-terminated C strings for exact equality without <cstring> or std::string.
bool sameWord(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

// [Part 6] Processes interactive commands (SHARE, TANKER, PIPES, BUDGET, TESTMAP, REPORT, QUIT).
void runCommandLoop(long long &state, long long ID,
                    long long N, long long PCT, long long VAR, long long M,
                    long long Omega, long long R, long long C, long long SM,
                    long long DIR, long long KW, long long KB, long long NR, long long K,
                    const char mType[], const long long mDemand[],
                    const char L1[], const char L2[], const int mNum[],
                    const int mLR[], const int mLC[],
                    const char basinMap[][MAX_C], const long long basinWater[], int numBasins,
                    long long p0, long long p1, long long p2,
                    long long p3, long long p4, long long p5) {
    char cmd[32];
    while (cin >> cmd) {
        if (sameWord(cmd, "QUIT")) break;
        else if (sameWord(cmd, "SHARE")) runPart2((int)N, PCT, VAR, mType, mDemand);
        else if (sameWord(cmd, "TANKER")) runPart3(state, ID, (int)M, Omega);
        else if (sameWord(cmd, "PIPES")) runPart5(state, ID, (int)NR, (int)K, 80);
        else if (sameWord(cmd, "TESTMAP")) handleTestMapCommand((int)DIR);
        else if (sameWord(cmd, "BUDGET")) {
            long long B = 0;
            if (cin >> B) runPart5(state, ID, (int)NR, (int)K, B);
        } else if (sameWord(cmd, "REPORT")) {
            runReport((int)N, mType, L1, L2, mNum, mLR, mLC, mDemand,
                      (int)R, (int)C, basinMap, numBasins, basinWater,
                      p0, p1, p2, p3, p4, p5);
        }
    }
}
// ==========================================
// MAIN BODY (Parts 0 through 6)
// ==========================================
int main() {
    cout << "KAREZ-26 by Nimra Shehzad, CMS ID 600838" << endl;
    long long ID = 600838, state = 0, N, PCT, VAR, M, Omega, R, C, SM, DIR, KW, KB, NR, K;
    computeParameters(ID, N, PCT, VAR, M, Omega, R, C, SM, DIR, KW, KB, NR, K);
    printParams(N, PCT, VAR, M, Omega, R, C, SM, DIR, KW, KB, NR, K);
    long long p0 = getP0Signature(N, PCT, VAR, M, Omega, R, C, SM, DIR, KW, KB, NR, K);
    cout << "P0 SIGNATURE = " << p0 << endl;

    char mType[MAX_N], L1[MAX_N], L2[MAX_N], basinMap[MAX_R][MAX_C];
    long long mSize[MAX_N], mDemand[MAX_N], basinWater[MAX_BASINS];
    int mNum[MAX_N], mLR[MAX_N], mLC[MAX_N], numBasins = 0;
    makeMohallas(state, ID, (int)N, mType, mSize, L1, L2, mNum, mLR, mLC, mDemand);
    long long p1 = printPeople((int)N, mType, mSize, L1, L2, mNum, mLR, mLC, mDemand);
    long long p2 = runPart2((int)N, PCT, VAR, mType, mDemand);
    long long p3 = runPart3(state, ID, (int)M, Omega);
    long long p4 = runPart4(state, ID, (int)R, (int)C, (int)SM, (int)DIR, (int)KW, (int)KB, basinMap, basinWater, numBasins);
    long long p5 = runPart5(state, ID, (int)NR, (int)K, 80);
    runReport((int)N, mType, L1, L2, mNum, mLR, mLC, mDemand, (int)R, (int)C, basinMap, numBasins, basinWater, p0, p1, p2, p3, p4, p5);
    runCommandLoop(state, ID, N, PCT, VAR, M, Omega, R, C, SM, DIR, KW, KB, NR, K, mType, mDemand, L1, L2, mNum, mLR, mLC, basinMap, basinWater, numBasins, p0, p1, p2, p3, p4, p5);
    return 0;
}
