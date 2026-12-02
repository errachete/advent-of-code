#include <iostream>
#include <fstream>
#include <unordered_map>

using namespace std;

int main()
{
    ifstream fin("input.txt");

    string program = "";
    fin >> program;
    fin.close();

    unordered_map<char,int> char_list = {{'r',0}, {'o',0}, {'y',0}, {'g',0}, {'b',0}, {'v',0}};
    for (char n : program)
        ++char_list[n];

    string order = "rvbgyo";
    int idx = 0, jump = 0;
    int result = (char_list[order[idx]])*6;
    for (idx = 1; idx < order.size(); ++idx)
    {
        if (char_list[order[idx]] != 0)
        {
            result += 5 - jump + (char_list[order[idx]]-1) * 6;
            jump = 0;
        }
        else
        {
            ++jump;
        }

    }

    cout << "Result: " << result << '\n';
    return 0;
}