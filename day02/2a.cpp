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

    unordered_map<char,int> base_loop = {{'r',0}, {'o',1}, {'y',2}, {'g',3}, {'b',4}, {'v',5}};
    char curr = 'r';

    int result = 0;
    for (char n : program)
    {
        if (base_loop[n] > base_loop[curr])
            result += (base_loop[n] - base_loop[curr]);
        else
            result += (base_loop.size() - base_loop[curr]) + base_loop[n];
        curr = n;
    }

    cout << "Result: " << result << '\n';
    return 0;
}