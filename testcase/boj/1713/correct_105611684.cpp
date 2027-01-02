#include <algorithm>
#include <iostream>
#include <vector>
#include <cassert>

using namespace std;

int rec_count[101], posted_time[101];

signed main() {
    int N, Q;
    cin >> N >> Q;
    for(int t=1; t<=Q; t++) {
        auto add_student = [&](int s) {
            if (!posted_time[s]) {
                posted_time[s] = t;
            }
            rec_count[s]++;
        };
        auto remove_student = [&](int s) {
            posted_time[s] = 0;
            rec_count[s] = 0;
        };

        int student;
        cin >> student;

        int posted_cnt = 0;
        for (int i = 1; i <= 100; i++) {
            if (posted_time[i])
                posted_cnt++;
        }
        if(posted_cnt < N) {
            add_student(student);
            continue;
        }
        vector<int> current_students;
        for(int i=1; i<=100; i++) {
            if(posted_time[i]) {
                current_students.push_back(i);
            }
        }
        assert(current_students.size() == N);

        if(find(current_students.begin(), current_students.end(), student) != current_students.end()) {
            add_student(student);
            continue;
        }

        int mn_rec_count = 10000, mn_posted_time = 10000, mn_student = 0;
        for(int cs: current_students) {
            if(rec_count[cs] < mn_rec_count || (rec_count[cs] == mn_rec_count && posted_time[cs] < mn_posted_time)) {
                mn_rec_count = rec_count[cs];
                mn_posted_time = posted_time[cs];
                mn_student = cs;
            }
        }
        remove_student(mn_student);
        add_student(student);
    }
    for(int i=1; i<=100; i++) {
        if(posted_time[i]) {
            cout << i << ' ';
        }
    }
}