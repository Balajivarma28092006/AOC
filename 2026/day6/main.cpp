#include <bits/stdc++.h>
#include <cmath>
#include <fstream>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>

using namespace std;

using ll = long long;

class Solution {
private:
  string tempFile;
  string actFile;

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
    int side = round(sqrt(unique.size()));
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

public:
  Solution(string t, string a) : tempFile(t), actFile(a) {}

  void run(bool test = false) {
    ifstream file(test ? tempFile : actFile);
    if (!file.is_open()) {
      cerr << "Failed to open input file\n";
      return;
    }
    solvePart1(file);
    file.close();
  }
};

int main() {
  Solution sol("test.txt", "inputs.txt");
  sol.run();

  Solution sol2("test.txt", "inputs.txt");
  sol2.run(true);
  return 0;
}
