#include <iostream>
#include <fstream>

using namespace std;


bool try_inst(const string & barcode, string instr)
{
    for (int i = 0; i < barcode.size(); ++i)
    {
        if (barcode[i] == '?')
            continue;
        else if (instr[i%instr.size()] == '?')
            instr[i%instr.size()] = barcode[i];
        else if (barcode[i] != instr[i%instr.size()])
            return false;
    }
    return true;
}

int main()
{
    ifstream fin("input.txt");

    string barcode = "";
    int result = 0;
    while (fin >> barcode)
    {
        int len = 1;
        while (!try_inst(barcode, barcode.substr(0,len)))
            ++len;
        result += len;
    }
    fin.close();

    cout << "Result: " << result << '\n';
    return 0;
}