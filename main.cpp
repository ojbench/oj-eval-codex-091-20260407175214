#include <bits/stdc++.h>
using namespace std;

// We implement a fast driver matching the ESet speedtest protocol
// described in the upstream repo test/1.cpp. We use std::set<long long>
// per index and maintain an "active" iterator state as specified.

static const int MAXS = 1000005; // dynamic vector to avoid static huge arrays

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Using vector of sets; size grows as needed on copy operations.
    vector< set<long long> > s(25); // In upstream test they used size 25

    // Iterator state shared across commands (valid only if an iterator
    // has been captured by a successful emplace or find operation).
    set<long long>::iterator it;
    bool valid = false;
    int it_a = -1; // which set the iterator belongs to
    int lst = 0;   // last index used for copy-construct assignment
    long long op;

    while ( (cin >> op) ){
        long long a,b,c;
        switch(op){
            case 0: {
                // emplace: 0 a b
                cin >> a >> b;
                if (a >= (long long)s.size()) s.resize(a+1);
                auto p = s[a].insert(b);
                if (p.second){
                    it = p.first;
                    it_a = (int)a;
                    valid = true;
                }
                break;
            }
            case 1: {
                // erase: 1 a b
                cin >> a >> b;
                if (a >= (long long)s.size()) s.resize(a+1);
                if (valid && it_a == (int)a && it != s[a].end() && *it == b) valid = false;
                s[a].erase(b);
                break;
            }
            case 2: {
                // copy: 2 a -> s[++lst] = s[a]
                cin >> a;
                if (a >= (long long)s.size()) s.resize(a+1);
                ++lst;
                if (lst >= (int)s.size()) s.resize(lst+1);
                s[lst] = s[a];
                break;
            }
            case 3: {
                // find: 3 a b -> print true/false, capture iterator if found
                cin >> a >> b;
                if (a >= (long long)s.size()) s.resize(a+1);
                auto it2 = s[a].find(b);
                if (it2 != s[a].end()){
                    cout << "true\n";
                    it = it2;
                    it_a = (int)a;
                    valid = true;
                } else {
                    cout << "false\n";
                }
                break;
            }
            case 4: {
                // range: 4 a l r -> count in [l,r]
                cin >> a >> b >> c; // b=l, c=r
                if (a >= (long long)s.size()) s.resize(a+1);
                if (b > c){
                    cout << 0 << '\n';
                    break;
                }
                auto lb = s[a].lower_bound(b);
                auto ub = s[a].upper_bound(c);
                size_t cnt = distance(lb, ub);
                cout << cnt << '\n';
                break;
            }
            case 5: {
                // print previous: if valid and (--it) exists, print *it else -1
                if (valid){
                    auto it2 = it;
                    // If iterator already at begin, -- should do nothing and become invalid per test logic
                    if (it == (s[it_a].begin())){
                        valid = false;
                    }
                }
                if (valid){
                    // Only decrement now if still valid and not begin
                    --it;
                    cout << *it << '\n';
                } else {
                    cout << -1 << '\n';
                }
                break;
            }
            case 6: {
                // print next: if valid and (++it) exists, print *it else -1
                if (valid){
                    auto it2 = it;
                    auto itnext = it2;
                    ++itnext;
                    if (itnext == s[it_a].end()){
                        valid = false;
                    } else {
                        it = itnext;
                        cout << *it << '\n';
                    }
                }
                if (!valid){
                    cout << -1 << '\n';
                }
                break;
            }
            default:
                // unknown op; ignore remaining input safely
                break;
        }
    }
    return 0;
}

