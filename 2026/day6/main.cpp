#include <bits/stdc++.h>
#include <cmath>
#include <fstream>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>

using namespace std;

using ll = long long;

class Solution {
private:
  string tempFile;
  string actFile;
  int side;
  /*
   * I need to find the indegrees of all the nodes so that
   * corners - 2
   * sides - 3
   * interior nodes = 4
   *
   * we need to do bfs from any one node of the corner to get nodes at distance
   * N-1/2
   */
  unordered_map<ll, vector<ll>> adj;

  void getSizeofGraph(ifstream &in, set<ll> &st) {
    string line;
    while (getline(in, line)) {
      // split at - first
      stringstream ss(line);
      ll key;
      char dash;
      ss >> key >> dash;
      st.insert(key);
      ll num;
      while (ss >> num) {
        st.insert(num);
        if (ss.peek() == ',') {
          ss.ignore();
        }
      }
    }
  }

  set<ll> unique;

  void solvePart1(ifstream &in) {
    getSizeofGraph(in, unique);

    in.clear();
    in.seekg(0, ios::beg); // again jump to the begining of the file

    string line;

    while (getline(in, line)) {
      stringstream ss(line);
      ll key;
      char dash;
      ss >> key >> dash;
      unique.insert(key);
      ll num;
      while (ss >> num) {
        adj[key].push_back(num);
        adj[num].push_back(key);

        if (ss.peek() == ',') {
          ss.ignore();
        }
      }
    }

    queue<ll> q;
    unordered_map<ll, int> dist;
    unordered_set<ll> visited;

    for (auto &[node, neighbors] : adj) {
        if (neighbors.size() == 2){
            visited.insert(node);
            q.push(node);
            dist[node] = 0;
        }
    }

    unordered_map<ll, int> mid;
    side = round(sqrt(unique.size()));
    int midDist = (side - 1) ;

    while(!q.empty()){
        auto curr = q.front();
        q.pop();

        if(dist[curr] == midDist) {
            mid[curr]++;
            continue;
        }
        for(auto nei: adj[curr]){
            if (!visited.count(nei)){
                visited.insert(nei);
                dist[nei] = dist[curr] + 1;
                q.push(nei);
            }
        }
    }
    for(auto [i, j]: mid) cout << "value: " << i  << " key: " << j << "\n";
  }

  void SolvePart2(ifstream& in, int side) {
      vector<vector<ll>> grid(side, vector<ll>(side, -1));
      // stores already used node, cause we cant keep the same thing at two places
      // and we dont keep two things are at same place
      unordered_set<ll> used;

      ll start = -1; // pick any corner
      for(auto &[node, nei]: adj){
          if(nei.size() == 2){
              start = node;
              break;
          }
      }
      grid[0][0] = start;
      used.insert(start);

      // pick any node to move forword
      grid[0][1] = *adj[start].begin();
      used.insert(grid[0][1]);

      // the current one should be having degree either 2, 3 not 4 cause its inside
      // and this can be get by the previous light
      for(int c = 2; c < side; c++){
          for(auto nei: adj[grid[0][c - 1]]){
              if(!used.count(nei) && adj[nei].size() <= 3){
                  grid[0][c] = nei;
                  used.insert(nei);
                  break; // we kept the first one
              }
          }
      }

      // now fill similar way for all the rows one by one
      for (int r = 1; r < side; r++) {
          for (int c = 0; c < side; c++) {
              for (ll nei : adj[grid[r - 1][c]]) {
                  if (!used.count(nei)) {
                      grid[r][c] = nei;
                      used.insert(nei);
                      break;
                  }
              }
          }
      }

     // this is just the positions of the lights in the grid
     unordered_map<ll, pair<ll, ll>> pos;
     for (int r = 0; r < side; r++) {
         for (int c = 0; c < side; c++) {
             pos[grid[r][c]] = {r, c};
         }
     }

     auto [r1, c1] = pos[1];
     auto [r2, c2] = pos[2];
     auto [r3, c3] = pos[3];
     auto [rt, ct] = pos[2026];

     double dr1 = r2 - r1, dc1 = c2 - c1; // steps from 1 to 2 on your grid
     double dr2 = r3 - r1, dc2 = c3 - c1; // steps from 1 to 3 on your grid

     // Given two equations:
     //   dr1 * rowStep + dc1 * colStep = d1
     //   dr2 * rowStep + dc2 * colStep = d2
     auto solve2x2 = [](double dr1, double dc1, double d1,
                        double dr2, double dc2, double d2) -> pair<double, double> {
         double det = dr1 * dc2 - dr2 * dc1;
         double rowStep = (d1 * dc2 - d2 * dc1) / det;
         double colStep = (dr1 * d2 - dr2 * d1) / det;
         return {rowStep, colStep};
     };

     // Real-world coordinates given by the puzzle
     pair<ll, ll> p1 = {47, 30}, p2 = {29, 59}, p3 = {56, 35};

     // Find how much x changes for +1 row and +1 col
     auto [dx_r, dx_c] = solve2x2(r2 - r1, c2 - c1, p2.first - p1.first,
                                  r3 - r1, c3 - c1, p3.first - p1.first);

     // Find how much y changes for +1 row and +1 col
     auto [dy_r, dy_c] = solve2x2(r2 - r1, c2 - c1, p2.second - p1.second,
                                  r3 - r1, c3 - c1, p3.second - p1.second);

     // Start at light 1 and step to light 2026
     ll x = llround(p1.first  + (rt - r1) * dx_r + (ct - c1) * dx_c);
     ll y = llround(p1.second + (rt - r1) * dy_r + (ct - c1) * dy_c);

     cout << x << "," << y << "\n";
  }
public:
  Solution(string t, string a) : tempFile(t), actFile(a) {}

  void run(bool test = false) {
    ifstream file(test ? tempFile : actFile);
    if (!file.is_open()) {
      cerr << "Failed to open input file\n";
      return;
    }
    solvePart1(file);

    file.clear();
    file.seekg(0, ios::beg);
    SolvePart2(file, side);
    file.close();
  }

};

int main() {
  Solution sol1("test.txt", "inputs.txt");
  sol1.run(true);

  Solution sol2("test.txt", "inputs.txt");
  sol2.run();

  Solution sol3("test.txt", "inputs.txt");
  sol3.run();

  Solution sol4("test.txt", "inputs.txt");
  sol4.run(true);
  return 0;
}
