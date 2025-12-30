#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <unordered_map>

using namespace std;
using llint = long long int;
// Ways to reach "out" that pass through...
struct marks
{
    llint none = -1;
    llint dac = -1;
    llint fft = -1;
    llint both = -1;
};


llint dfs(const string& cur, bool dac, bool fft, const unordered_map<string, vector<string>>& graph, unordered_map<string, marks>& dp)
{
    if (cur == "out")
        return (dac && fft) ? 1 : 0;

    if (cur == "dac") dac = true;
    if (cur == "fft") fft = true;

    if (dac && fft)
    {
        if (dp[cur].both != -1)
            return dp[cur].both;
        dp[cur].both = 0;
        for (const string& next : graph.at(cur))
            dp[cur].both += dfs(next, dac, fft, graph, dp);
        return dp[cur].both;
    }
    else if (dac)
    {
        if (dp[cur].dac != -1)
            return dp[cur].dac;
        dp[cur].dac = 0;
        for (const string& next : graph.at(cur))
            dp[cur].dac += dfs(next, dac, fft, graph, dp);
        return dp[cur].dac;
    }
    else if (fft)
    {
        if (dp[cur].fft != -1)
            return dp[cur].fft;
        dp[cur].fft = 0;
        for (const string& next : graph.at(cur))
            dp[cur].fft += dfs(next, dac, fft, graph, dp);
        return dp[cur].fft;
    }
    else
    {
        if (dp[cur].none != -1)
            return dp[cur].none;
        dp[cur].none = 0;
        for (const string& next : graph.at(cur))
            dp[cur].none += dfs(next, dac, fft, graph, dp);
        return dp[cur].none;
    }
}

int main()
{
    ifstream fin("input.txt");

    string line;
    unordered_map<string, vector<string>> graph;
    unordered_map<string, marks> dp;
    while(getline(fin, line))
    {
        istringstream sin(line);
        string origin;
        sin >> origin;
        origin = origin.substr(0, origin.size()-1);
        graph[origin] = vector<string>();
        dp[origin] = marks();
        string dest;
        while (sin >> dest)
            graph[origin].push_back(dest);
    }
    fin.close();

    int result = 0;
    dfs("svr", false, false, graph, dp);

    cout << "Result: " << dp["svr"].none << '\n';
    return 0;
}