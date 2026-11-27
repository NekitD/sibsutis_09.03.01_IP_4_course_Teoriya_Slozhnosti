#include <iostream>
#include <string>
#include <algorithm>
#include <vector>

using namespace std;

int T = 0;


string trim(string s)
{
    size_t pos = s.find_first_not_of('0');
    if (pos == string::npos)
    {
        return "0";
    }
    return s.substr(pos);
}


string add(string x, string y)
{
    string res = "";
    int carry = 0;
    int i = x.length() - 1;
    int j = y.length() - 1;

    while(i >= 0 || j >= 0 || carry > 0)
    {
        int sum = carry;
        if (i >= 0)
        {
            sum += x[i] - '0';
            i--;
        }
        if (j >= 0)
        {
            sum += y[j] - '0';
            j--;
        }
        res += (sum % 10) + '0';
        carry = sum / 10;
    }
    reverse(res.begin(), res.end());
    return trim(res);
}


string multiplyColumn(string x, string y)
{
    x = trim(x);
    y = trim(y);

    string indent = "  ";

    cout << indent << "multiplyColumn(" << x << ", " << y << ")" << endl;

    if (x == "0" || y == "0")
    {
        cout << indent << "  result = 0 (mult on 0)" << endl;
        return "0";
    }

    int n = x.length();
    int m = y.length();

    vector<int> result(n + m, 0);


    for(int i = n - 1; i >= 0; i--)
    {
        for(int j = m - 1; j >= 0; j--)
        {
            int digitX = x[i] - '0';
            int digitY = y[j] - '0';
            int product = digitX * digitY;

            T++;

            int posLow = (n - 1 - i) + (m - 1 - j);
            int posHigh = posLow + 1;

            result[posLow] += product % 10;
            result[posHigh] += product / 10;

            int k = posLow;
            while(result[k] >= 10)
            {
                result[k + 1] += result[k] / 10;
                result[k] %= 10;
                k++;
            }

            cout << indent << "  " << digitX << " * " << digitY << " = " << product << "  -> add  " << posLow << endl;
        }
    }


    string res = "";
    for(int i = n + m - 1; i >= 0; i--)
    {
        res += (result[i] + '0');
    }

    res = trim(res);

    cout << indent << "  result = " << res << endl;

    return res;
}

int main()
{
    string a = "9999999999999999999999", b = "9999999999999999999999";

    string result = multiplyColumn(a, b);

    cout << endl << "Result: " << result << endl;
    cout << "Operations (digit*digit multiplications): " << T << endl;

    return 0;
}
