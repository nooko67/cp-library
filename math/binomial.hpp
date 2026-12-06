#pragma once

#include <vector>

namespace nook {
    template<class T>
    struct Binomial {
        std::vector<T> f, g;

        Binomial(int MAX = 0) {
            f.resize(1, T(1));
            g.resize(1, T(1));
            extend(MAX + 1);
        }

        void extend(int m = - 1) {
            int n = f.size();
            if(m == -1) m = 2 * n;
            if(n >= m) return;
            f.resize(m);
            g.resize(m);
            for(int i = n; i < m; i ++) f[i] = f[i - 1] * T(i);
            g[m - 1] = T(1) / f[m - 1];
            for(int i = m - 1; i > n; i --) g[i - 1] = g[i] * T(i);
        }

        T fact(int i) {
            if(i < 0) return 0;
            while(i >= (int)f.size()) extend();
            return f[i];
        }

        T invfact(int i) {
            if(i < 0) return 0;
            while(i >= (int)g.size()) extend();
            return g[i];
        }

        T C(int a, int b) {
            if(a < b || b < 0) return 0;
            return fact(a) * invfact(b) * invfact(a - b);
        }

        T P(int a, int b) {
            if(a < b || b < 0) return 0;
            return fact(a) * invfact(a - b);
        }

        T inv(int i) {
            if(i < 0) return inv(- i) * T(- 1);
            if(i == 0) return 1;
            return fact(i - 1) * invfact(i);
        }

        T Catalan(int i) {
            if(i < 0) return 0;
            return fact(2 * i) * invfact(i + 1) * invfact(i);
        }
    };
} //namespace nook
