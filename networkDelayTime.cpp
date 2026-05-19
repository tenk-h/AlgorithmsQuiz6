class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector <vector<pair<int, int>>> graph(n+1);
        for (int i = 0; i < times.size(); i++) {
            int x = times[i][0];
            int y = times[i][1];
            int z = times[i][2];
            graph[x].push_back({y, z});
        }
        vector<int> dist(n+1, INT_MAX);
        dist[k] = 0;
        priority_queue<pair<int, int>, vector<pair<int, int>>,greater<pair<int, int>>> pq;
        pq.push({0, k});
        while (!pq.empty()) {
            int currenttime = pq.top().first;
            int node = pq.top().second;
            pq.pop();
            if (currenttime > dist[node]) {
                continue;
            }
            for (int i = 0; i < graph[node].size();i++) {
                int nextNode = graph[node][i].first;
                int time = graph[node][i].second;
                int newtime = currenttime + time;
                if (newtime < dist[nextNode]) {
                    dist[nextNode] = newtime;
                    pq.push({newtime,nextNode});
                }
            }
        }
        int answer = 0;
        for (int i = 1; i <= n; i++) {
            if (dist[i] == INT_MAX) {
                return -1;
            }
            answer = max(answer,dist[i]);
        }
        return answer;
    }
};

