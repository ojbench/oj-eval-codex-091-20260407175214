#include <bits/stdc++.h>
#include <bits/extc++.h>
using namespace std;
using namespace __gnu_pbds;

// Use PBDS order-statistics tree for O(log n) range queries.
template <typename T>
using ostree = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector< ostree<long long> > s(25);

    ostree<long long>::iterator it;
    bool valid = false;
    int it_a = -1;
    int lst = 0;
    long long op;

    while ( (cin >> op) ){
        long long a,b,c;
        switch(op){
            case 0: {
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
                cin >> a >> b;
                if (a >= (long long)s.size()) s.resize(a+1);
                if (valid && it_a == (int)a && it != s[a].end() && *it == b) valid = false;
                s[a].erase(b);
                break;
            }
            case 2: {
                cin >> a;
                if (a >= (long long)s.size()) s.resize(a+1);
                ++lst;
                if (lst >= (int)s.size()) s.resize(lst+1);
                s[lst] = s[a];
                break;
            }
            case 3: {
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
                cin >> a >> b >> c;
                if (a >= (long long)s.size()) s.resize(a+1);
                if (b > c){
                    cout << 0 << '\n';
                    break;
                }
                size_t left = s[a].order_of_key(b);
                size_t right;
                if (c == LLONG_MAX) right = s[a].size();
                else right = s[a].order_of_key(c + 1);
                size_t cnt = (right >= left) ? (right - left) : 0;
                cout << cnt << '\n';
                break;
            }
            case 5: {
                if (valid){
                    if (it == s[it_a].begin()){
                        valid = false;
                    }
                }
                if (valid){
                    --it;
                    cout << *it << '\n';
                } else {
                    cout << -1 << '\n';
                }
                break;
            }
            case 6: {
                if (valid){
                    auto itnext = it;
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
                break;
        }
    }
    return 0;
}
