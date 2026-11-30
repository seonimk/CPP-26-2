#include <iostream>
#include <fstream>  // 파일스트림을 위한 헤더
using namespace std;

int main() {
    // 파일의 입력 스트림 생성 및 초기화
    ifstream is { "number.txt" };
    if (!is) {
        cerr << "파일 오픈에 실패하였습니다" << endl;
        exit(1);
    }

    int number;
    // 파일 데이터 변수에 저장
    while(is >> number) {
        cout << number << " ";
    }

    cout << endl;
    cout << number;
    
    return 0;
}