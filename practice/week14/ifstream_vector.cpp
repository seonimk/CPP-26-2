#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

class TempData {
public:
    int hour;
    double temperature;
};

int main() {
    ifstream is { "temp.txt" };
    if(!is) {
        cerr << "파일 오픈에 실패하였습니다." << endl;
        exit(1);
    }

    vector<TempData> temp;
    int hour;
    double temperature;
    while(is >> hour >> temperature) {
        temp.push_back(TempData{ hour, temperature});
    }
    for ( TempData t : temp ) {
        cout << t.hour << "시 : 온도 " << t.temperature << endl;
    }

    return 0;
}