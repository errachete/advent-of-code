#include <iostream>
#include <fstream>
#include <queue>
#include <vector>
#include <unordered_map>

using namespace std;

using ii = pair<int,int>; 

int main()
{
    ifstream fin("input.txt");

    int value = 0;
    unordered_map<int,int> list;
    while (fin >> value)
    {
        if (!list.count(value)) list[value] = 0;
        ++list[value];
    }
    fin.close();

    priority_queue<ii, vector<ii>, greater<ii>> pq;
    for (const ii & v : list) pq.push({v.second, v.first});

    int result = 1;
    for (int i = 0; i < 3; ++i)
    {
        result *= pq.top().second;
        pq.pop();
    }

    cout << "Result: " << result << '\n';
    return 0;
}