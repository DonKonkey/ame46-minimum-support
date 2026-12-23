// Independent support checker for Section 9.4. See tester.md for the contract.
#include <algorithm>
#include <array>
#include <charconv>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
using Mask = std::uint64_t;
using Count = std::uint64_t;
constexpr int Q = 6, N = Q*Q, W = N*N;
Mask bit(int x) { return Mask{1} << x; }
int size(Mask m) { return __builtin_popcountll(m); }
int first(Mask m) { return __builtin_ctzll(m); }  // only on nonempty masks
bool singleton(Mask m) { return m && !(m & (m-1)); }
void increment(Count& n) {
    if (n == std::numeric_limits<Count>::max()) throw std::overflow_error("counter");
    ++n;
}

// Complementary orientations are consecutive: AB CD, AC BD, AD BC.
struct Index {
    int row[W][6]{};
    int word[6][N][N]{};
    Index() {
        for (int w=0; w<W; ++w) {
            int a=w/216, b=w/36%6, c=w/6%6, d=w%6;
            const int keys[] = {6*a+b, 6*c+d, 6*a+c, 6*b+d, 6*a+d, 6*b+c};
            for (int q=0; q<6; ++q) {
                row[w][q] = keys[q];
                word[q][keys[q]][keys[q^1]] = w;
            }
        }
        for (int w=0; w<W; ++w)
            for (int q=0; q<6; ++q)
                if (word[q][row[w][q]][row[w][q^1]] != w)
                    throw std::logic_error("inconsistent index");
    }
};
const Index indexer;

struct Set {
    Mask line[6][N]{};
    int count = 0;
    bool has(int w) const { return line[0][w/N] & bit(w%N); }
    void add(int w) { // absent
        for (int q=0; q<6; ++q)
            line[q][indexer.row[w][q]] |= bit(indexer.row[w][q^1]);
        ++count;
    }
    void remove(int w) { // present
        for (int q=0; q<6; ++q)
            line[q][indexer.row[w][q]] &= ~bit(indexer.row[w][q^1]);
        --count;
    }
};
struct Board { Set allowed, required; };

struct Solver {
    const int lines, target;
    Mask active[6]{};
    Count visits = 0;
    Set witness{};
    Solver(int p, int k) : lines(p), target(k) {}

    // Final, exact test. Every pair of distinct rows is checked in both
    // orientations of each split, including rows that never meet.
    bool finish(const Set& s) {
        if (s.count != target) throw std::logic_error("bad terminal cardinality");
        for (int q=0; q<6; ++q) {
            for (Mask rows=active[q]; rows; ) {
                int r=first(rows);
                rows &= rows-1;
                Mask x=s.line[q][r];
                if (size(x) < 2) return false;
                for (Mask other=rows; other; other &= other-1)
                    if (singleton(x & s.line[q][first(other)])) return false;
            }
        }
        witness=s;
        return true;
    }

    // All choices on a single row must be pairs of compatible columns,
    // or larger sets in which every pair is compatible.
    static bool revise(Board& b, int q, int r, bool noSlack) {
        Set& s=b.allowed;
        Set& l=b.required;
        const Mask avail=s.line[q][r], must=l.line[q][r];
        Mask blocked = (noSlack && size(must)>=2) ? (avail & ~must) : 0;
        Mask any=0, every=avail;
        const Mask* transposed=s.line[q^1];
        for (Mask left=avail & ~blocked; left; ) {
            int c=first(left);
            left &= left-1;
            Mask others=transposed[c] & ~bit(r);
            for (Mask right=left; right; right &= right-1) {
                int d=first(right);
                Mask pair=bit(c)|bit(d), shared=others & transposed[d];
                if (!shared) {
                    if (must & bit(c)) blocked |= bit(d);
                    if (must & bit(d)) blocked |= bit(c);
                    continue;
                }
                any |= pair;
                every &= pair;
                if ((must & pair)==pair && singleton(shared)) {
                    // The only other common row must use both columns.
                    int t=first(shared);
                    if (!(l.line[q][t] & bit(c))) l.add(indexer.word[q][t][c]);
                    if (!(l.line[q][t] & bit(d))) l.add(indexer.word[q][t][d]);
                }
            }
        }
        blocked |= avail & ~any;
        if (!any || (blocked & (must|every))) return false;
        for (Mask m=blocked; m; m &= m-1)
            s.remove(indexer.word[q][r][first(m)]);
        for (Mask m=every & ~must; m; m &= m-1)
            l.add(indexer.word[q][r][first(m)]);
        return true;
    }

    bool search(Board& b) {
        increment(visits);
        Set& s=b.allowed;
        Set& l=b.required;
        for (;;) {
            if (s.count<target || l.count>target) return false;
            if (s.count==target) return finish(s);
            if (l.count==target) return finish(l);
            int oldS=s.count, oldL=l.count;
            for (int q=0; q<6; ++q) {
                int lower=0;
                for (Mask m=active[q]; m; m &= m-1) {
                    int r=first(m);
                    if (size(s.line[q][r])<2) return false;
                    lower += std::max(2,size(l.line[q][r]));
                }
                if (lower>target) return false;
                for (Mask m=active[q]; m; m &= m-1)
                    if (!revise(b,q,first(m),lower==target)) return false;
            }
            if (s.count==oldS && l.count==oldL) break;
        }

        // Prefer a line still short of two entries, then fewest undecided.
        int best=2*N+2, pivot=-1;
        for (int q=0; q<6; ++q)
            for (Mask m=active[q]; m; m &= m-1) {
                int r=first(m);
                Mask fixed=l.line[q][r], choices=s.line[q][r] & ~fixed;
                if (!choices) continue;
                int score=size(choices)+(size(fixed)>=2 ? N+1 : 0);
                if (score<best) {
                    best=score;
                    pivot=indexer.word[q][r][first(choices)];
                }
            }
        if (pivot<0) throw std::logic_error("unresolved board without a pivot");
        Board yes=b;
        yes.required.add(pivot);
        if (search(yes)) return true;
        s.remove(pivot);
        return search(b);
    }

    bool solve(const std::vector<int>& words) {
        Board b{};
        for (int w:words) {
            if (w<0 || w>=W || b.allowed.has(w))
                throw std::invalid_argument("word out of range or repeated");
            b.allowed.add(w);
        }
        bool missing=false;
        for (int q=0; q<6; ++q) {
            active[q]=0;
            for (int r=0; r<N; ++r)
                if (b.allowed.line[q][r]) active[q] |= bit(r);
            if (size(active[q])>lines)
                throw std::invalid_argument("too many distinct lines in a projection");
            if (size(active[q])<lines) missing=true;
        }
        if (missing) {
            increment(visits); // rejected root
            return false;
        }
        return search(b);
    }
};

// A separate brute-force oracle for all subdomains of a 2 x 2 x 2 x 2 cube.
// Use four explicit bits and all six choices of the pair defining a row.
bool binaryOK(int subset) {
    for (int i=0; i<4; ++i) for (int j=i+1; j<4; ++j) {
        int table[4][4]{};
        for (int w=0; w<16; ++w) if (subset & (1<<w)) {
            int r=0, c=0;
            for (int k=0; k<4; ++k) {
                int x=(w>>k)&1;
                if (k==i || k==j) r=2*r+x;
                else c=2*c+x;
            }
            table[r][c]=1;
        }
        for (int r=0; r<4; ++r) {
            int deg=0;
            for (int k=0; k<4; ++k) deg+=table[r][k];
            if (deg<2) return false;
            for (int t=0; t<r; ++t) {
                int common=0;
                for (int k=0; k<4; ++k) common+=table[r][k]*table[t][k];
                if (common==1) return false;
            }
        }
    }
    return true;
}

void selfTest() {
    // can[m] has bit k set exactly when m contains a valid k-subset.
    std::vector<unsigned> can(1<<16);
    std::array<int,16> encoded{};
    int parity=0;
    for (int w=0; w<16; ++w) {
        // Relabel the binary coordinates. Exercise both high and low mask bits.
        encoded[w]=(w&1 ? 5 : 0)*216+(w&2 ? 5 : 1)*36
                  +(w&4 ? 0 : 5)*6+(w&8 ? 4 : 0);
        if (!(size(w)%2)) parity |= 1<<w;
    }
    for (int m=0; m<(1<<16); ++m) {
        if (binaryOK(m)) can[m] |= 1u<<size(m);
        for (int v=m; v; v &= v-1) can[m] |= can[m^(v & -v)];
    }
    if (!(can[parity] & (1u<<8)) || (can[parity^3] & (1u<<8)))
        throw std::logic_error("binary oracle controls failed");
    Count tested=0, positive=0, visits=0;
    for (int m=0; m<(1<<16); ++m) {
        std::vector<int> words;
        for (int i=0; i<16; ++i) if (m & (1<<i)) words.push_back(encoded[i]);
        for (int k=8; k<=16; ++k) {
            Solver solver(4,k);
            bool ok=solver.solve(words);
            if (ok != bool(can[m] & (1u<<k)))
                throw std::logic_error("binary mismatch m="+std::to_string(m)+" k="+std::to_string(k));
            if (ok) {
                int chosen=0;
                for (int i=0; i<16; ++i)
                    if (solver.witness.has(encoded[i])) chosen |= 1<<i;
                if ((chosen & ~m) || size(chosen)!=k || !binaryOK(chosen))
                    throw std::logic_error("invalid witness");
                ++positive;
            }
            ++tested;
            visits+=solver.visits;
        }
    }
    if (!positive || positive==tested || visits==tested)
        throw std::logic_error("insufficient test coverage");
    std::cout << "self-test passed cases=" << tested << " positive=" << positive
              << " negative=" << tested-positive << " visits=" << visits << '\n';
}

struct Parse {
    const char* p;
    const char* end;
    void skip() {
        while (p!=end && (*p==' ' || *p=='\t' || *p=='\r')) ++p;
    }
    int integer() {
        skip();
        int v=0;
        auto res=std::from_chars(p,end,v);
        if (res.ec!=std::errc{} || (res.ptr!=end && *res.ptr!=' ' &&
            *res.ptr!='\t' && *res.ptr!='\r')) throw std::invalid_argument("expected decimal integer");
        p=res.ptr;
        return v;
    }
    void done() {
        skip();
        if (p!=end) throw std::invalid_argument("trailing input");
    }
};
int argument(const std::string& s) {
    Parse parser{s.data(),s.data()+s.size()};
    int v=parser.integer();
    parser.done();
    return v;
}
} // namespace

int main(int argc, char** argv) {
    Count read=0;
    try {
        std::ios::sync_with_stdio(false);
        std::cin.tie(nullptr);
        if (argc==2 && std::string(argv[1])=="--self-test") {
            selfTest();
            return 0;
        }
        int p=17, k=40;
        if (argc==4 && std::string(argv[1])=="--test-targets") {
            p=argument(argv[2]);
            k=argument(argv[3]);
            if (p<1 || p>N || k<2*p || k>p*p)
                throw std::invalid_argument("require 1 <= p <= 36 and 2p <= k <= p*p");
        } else if (argc!=1) {
            throw std::invalid_argument("usage: tester [--self-test | --test-targets P K]");
        }
        Solver solver(p,k);
        std::string line;
        std::vector<int> domain;
        auto report=[&](int survivors) {
            std::cout << "lines=" << p << " target=" << k << " read=" << read
                      << " visited=" << solver.visits << " survivors=" << survivors << '\n';
        };
        while (std::getline(std::cin,line)) {
            increment(read);
            Parse parser{line.data(),line.data()+line.size()};
            int id=parser.integer(), n=parser.integer();
            if (n<0 || n>W) throw std::invalid_argument("bad domain size");
            domain.clear();
            for (int i=0; i<n; ++i) domain.push_back(parser.integer());
            parser.done();
            if (solver.solve(domain)) {
                report(1);
                std::cout << "STOP witness record=" << read << " id=" << id << " words=" << k;
                for (int w=0; w<W; ++w) if (solver.witness.has(w)) std::cout << ' ' << w;
                std::cout << '\n';
                return 1;
            }
        }
        if (std::cin.bad() || !std::cin.eof()) throw std::runtime_error("stdin read failed");
        if (!read) throw std::invalid_argument("empty input");
        report(0);
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "ERROR at record " << read << ": " << e.what() << '\n';
        return 2;
    }
}
