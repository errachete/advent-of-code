#include <iostream>
#include <fstream>
#include <set>
#include <map>

using namespace std;

int main()
{
    ifstream fin("input.txt");

    map<int,set<int>> by_rows;
    int r = 0;
    string line = "";
    getline(fin,line);
    while (!line.empty())
    {
        for (int c = 0; c < line.size(); ++c)
        {
            if (line[c] == '#')
            {
                if (!by_rows.count(r)) by_rows[r] = set<int>();
                by_rows[r].insert(c);
            }
        }
        ++r;
        getline(fin,line);
    }
    fin.close();

    
    int result = 0;
    for (const pair<int,set<int>> & row : by_rows)
    {
        int r1 = row.first;
        for (set<int>::iterator c1 = row.second.begin(); c1 != row.second.end(); ++c1) // 1st: (r1, *c1)
        {
            set<int>::iterator c2 = c1; ++c2;
            for (c2; c2 != row.second.end(); ++c2) // 2nd: (r1, *c2)
            {
                int size = *c2 - *c1;
                if (by_rows.count(r1+size) &&
                    by_rows[r1+size].count(*c1) &&  // 3rd: (r1+size, *c1)
                    by_rows[r1+size].count(*c2))    // 4th: (r1+size, *c2)
                    ++result;
            }
        }
    }


    cout << "Result: " << result << '\n';
    return 0;
}