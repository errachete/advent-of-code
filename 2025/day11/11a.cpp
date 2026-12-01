#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <unordered_map>

using namespace std;


int dfs(const string& cur, const unordered_map<string, vector<string>>& graph, unordered_map<string, int>& dp)
{
    if (cur == "out")
        return 1;

    if (dp[cur] != -1)
        return dp[cur];

    dp[cur] = 0;
    for (string next: graph.at(cur))
    {
        dp[cur] += dfs(next, graph, dp);
    }
    return dp[cur];
}

int main()
{
    ifstream fin("input.txt");

    string line;
    unordered_map<string, vector<string>> graph;
    unordered_map<string, int> dp;
    while(getline(fin, line))
    {
        istringstream sin(line);
        string origin;
        sin >> origin;
        origin = origin.substr(0, origin.size()-1);
        graph[origin] = vector<string>();
        dp[origin] = -1;
        string dest;
        while (sin >> dest)
            graph[origin].push_back(dest);
    }
    fin.close();

    int result = 0;
    dfs("you", graph, dp);

    cout << "Result: " << dp["you"] << '\n';
    return 0;
}