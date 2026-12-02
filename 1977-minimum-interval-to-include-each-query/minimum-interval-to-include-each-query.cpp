class Solution {
public:
    vector<int> minInterval(vector<vector<int>>& intervals, vector<int>& queries) {

        sort(intervals.begin(), intervals.end());

        vector<pair<int,int>> sortedQueries;

        for (int i = 0; i < queries.size(); i++) {
            sortedQueries.push_back({queries[i], i});
        }

        sort(sortedQueries.begin(), sortedQueries.end());

        priority_queue<
            pair<int,int>,
            vector<pair<int,int>>,
            greater<pair<int,int>>
        > minHeap;

        int q = queries.size();
        int n = intervals.size();

        vector<int> answer(q, -1);

        int j = 0;

        for (int i = 0; i < q; i++) {

            int query = sortedQueries[i].first;
            int originalIndex = sortedQueries[i].second;

            while (j < n && intervals[j][0] <= query) {

                int left = intervals[j][0];
                int right = intervals[j][1];

                minHeap.push({right - left + 1, right});

                j++;
            }

            while (!minHeap.empty() && minHeap.top().second < query) {
                minHeap.pop();
            }

            if (!minHeap.empty()) {
                answer[originalIndex] = minHeap.top().first;
            }
        }

        return answer;
    }
};