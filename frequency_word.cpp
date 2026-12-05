#include <bits/stdc++.h>
#include "pr_map.h"
using namespace std;

int main() {
    string s;
    getline(cin, s);
    pr_map m;
    string t = "";
    for (char i: s) {
        if (i != ' ') {
            t += i;
        } else if (t != "") {
            if (m.contains(t)) {
                m.change(t, m.get(t) + 1);
            } else {
                m.add(t, 1);
            }
            t = "";
        }
    }
    if (t != "") {
        if (m.contains(t)) {
            m.change(t, m.get(t) + 1);
        } else {
            m.add(t, 1);
        }
        t = "";
    }
    for (char i: s) {
        if (i != ' ') {
            t += i;
        } else {
            if (m.contains(t)) {
                cout << t << " " << m.get(t) << endl;
                m.remove(t);
            }
            t = "";
        }
    }
    if (t != "") {
        if (m.contains(t)) {
            cout << t << " " << m.get(t);
        }
    }
}
