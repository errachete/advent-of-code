#include <iostream>
#include <fstream>
#include <algorithm>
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
    for (map<int,set<int>>::iterator r1 = by_rows.begin(); r1 != by_rows.end(); ++r1)
    {
        for (set<int>::iterator c1 = r1->second.begin(); c1 != r1->second.end(); ++c1) // 1st: (r1->first, *c1)
        {
            map<int,set<int>>::iterator r2 = r1;
            for (r2; r2 != by_rows.end(); ++r2)
            {
                set<int>::iterator c2 = upper_bound(r2->second.begin(),r2->second.end(),*c1); 
                for (c2; c2 != r2->second.end(); ++c2) // 2nd: (r2->first, *c2)
                {
                    int r_diff = r2->first - r1->first;
                    int c_diff = *c2 - *c1;
                    int r3 = r1->first + c_diff; int c3 = *c1 - r_diff; // 3rd: (r3, c3)
                    int r4 = r2->first + c_diff; int c4 = *c2 - r_diff; // 4th: (r4, c4)
                    if (by_rows.count(r3) && by_rows[r3].count(c3) &&   // 3rd is valid
                        by_rows.count(r4) && by_rows[r4].count(c4))     // 4th is valid
                        ++result;                    
                }
            }
        }
    }


    cout << "Result: " << result << '\n';
    return 0;
}