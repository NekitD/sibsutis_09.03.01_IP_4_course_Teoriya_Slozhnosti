#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {
    const int COL = 3;
    int w[COL] = {3, 5, 7};
    int v[COL] = {8, 14, 20};
    string names[COL] = {
        "a(3kg,8r)", 
        "b(5kg,14r)", 
        "c(7kg,20r)"};

    int M = 5000000;

    cout << "==================================================" << endl;
    cout << "backpack M = " << M << " kg" << endl;
    cout << "==================================================" << endl;
    cout << endl;

    vector<int> R(M + 1, 0);
    vector<string> output(M + 1, "");

    for(int i = 1; i <= M; i++)
    {
        int best = 0;
        int bestItem = -1;

        output[i] += "R[" + to_string(i) + "]: ";

        for(int j = 0; j < COL; j++)
        {
            if(i - w[j] >= 0)
            {
                int cand = R[i - w[j]] + v[j]; 
                output[i] += "R[" + to_string(i - w[j]) + "]+" + to_string(v[j]) + "=" + to_string(R[i - w[j]]) + "+" + to_string(v[j]) + "=" + to_string(cand); 
                if(cand > best) 
                {
                    best = cand;
                    bestItem = j;
                }
                if(j < COL - 1)
                {
                    output[i] += ", ";
                }
            }
            else
            {
                output[i] += "object " + names[j] + " null";
                if(j < COL - 1)
                {
                    output[i] += ", ";
                }
            }
        }
        R[i] = best;
        output[i] += "  => R[" + to_string(i) + "] = " + to_string(best);
        if(bestItem >= 0) 
        {
            output[i] += " (added " + names[bestItem] + ")";
        }
    }

    vector<int> count(COL, 0); 
    int i = M;
    while(i > 0)
    {
        bool found = false;
        //cout << "i = " << i << " (R[" << i << "] = " << R[i] << "): ";

        for(int j = 0; j < COL; j++)
        {
            if(i - w[j] >= 0) 
            {
                int cand = R[i - w[j]] + v[j]; 
                //cout << "R[" << i - w[j] << "]+" << v[j] << "=" << R[i - w[j]] << "+" << v[j] << "=" << cand;
                if(cand == R[i])
                {
                    //cout << " == R[" << i << "] -> " << names[j] << endl;
                    count[j]++;
                    i -= w[j];
                    found = true;
                    break;
                }
                else
                {
                    //cout << " != " << R[i] << ", ";
                }
            }
        }
    	if(!found)
        {
            cout << "stop" << endl;
            break;
        }
    }
    cout << endl;
	
	for(int i = M - 10; i <= M; i++){
		cout << output[i] << endl;
	}

    cout << "--- RESULT ---" << endl;
    int total_w = 0, total_v = 0;
    for(int j = 0; j < COL; j++)
    {
        cout << "  " << names[j] << " x " << count[j] << endl;
        total_w += count[j] * w[j];
        total_v += count[j] * v[j];
    }
    cout << " Total weight = " << total_w << " kg" << endl;
    cout << " Total cost = " << total_v << " rub." << endl;
    cout << endl << endl;


    return 0;
}
