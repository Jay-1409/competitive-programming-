class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        vector<map<int, pair<int, int>>> store;

        int n = land.size();
        int m = land[0].size();

        vector<vector<int>> dxn = {
            {0, 1}, {1, 0}, {0, -1}, {-1, 0}
        };

        int herd_cnt = 0;
        map<int, pair<int, int>> running_herd;

        auto dfs = [&](int x, int y, auto&& self) -> void {
            land[x][y] = 0;

            int key = (x + 1) + (y + 1);
            running_herd[key] = {x, y};

            for (auto& i : dxn) {
                int nx = x + i[0];
                int ny = y + i[1];

                if (nx < 0 || ny < 0 || nx >= n || ny >= m
                    || land[nx][ny] == 0) {
                    continue;
                }

                self(nx, ny, self);
            }
        };

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (land[i][j] == 1) {
                    dfs(i, j, dfs);

                    store.push_back(running_herd);
                    running_herd.clear();

                    herd_cnt++;
                }
            }
        }

        vector<vector<int>> ans;

        for (auto& herd : store) {
            auto top_left = herd.begin()->second;
            auto bottom_right = herd.rbegin()->second;

            ans.push_back({
                top_left.first,
                top_left.second,
                bottom_right.first,
                bottom_right.second
            });
        }

        return ans;
    }
};