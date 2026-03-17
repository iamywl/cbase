// new_delete.cpp - new/delete를 이용한 동적 메모리 관리 예제
// 컴파일: g++ -std=c++17 -Wall new_delete.cpp -o new_delete

#include <iostream>
using namespace std;

int main() {
    // ===== 1. 단일 변수 동적 할당 =====
    cout << "===== 단일 변수 동적 할당 =====" << endl;

    // new로 메모리 할당
    int* pNum = new int;       // 초기화 없이 할당
    *pNum = 42;
    cout << "pNum이 가리키는 값: " << *pNum << endl;
    cout << "pNum의 주소: " << pNum << endl;

    // 할당과 동시에 초기화
    int* pInit = new int(100);
    cout << "pInit이 가리키는 값: " << *pInit << endl;

    // 메모리 해제
    delete pNum;
    delete pInit;
    pNum = nullptr;   // 해제 후 nullptr 설정 (좋은 습관)
    pInit = nullptr;

    // ===== 2. 동적 배열 =====
    cout << "\n===== 동적 배열 =====" << endl;

    int size;
    cout << "배열 크기를 입력하세요: ";
    cin >> size;

    // 실행 시점에 크기가 결정되는 배열 생성
    int* arr = new int[size];

    // 값 저장
    for (int i = 0; i < size; i++) {
        arr[i] = (i + 1) * 10;
    }

    // 값 출력
    cout << "배열 요소: ";
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    // 배열 메모리 해제 (delete[] 사용!)
    delete[] arr;
    arr = nullptr;

    // ===== 3. 동적 할당으로 성적 관리 =====
    cout << "\n===== 동적 성적 관리 =====" << endl;

    int numStudents;
    cout << "학생 수를 입력하세요: ";
    cin >> numStudents;

    // 학생 수만큼 동적 배열 생성
    double* scores = new double[numStudents];

    // 점수 입력
    for (int i = 0; i < numStudents; i++) {
        cout << "학생 " << (i + 1) << "의 점수: ";
        cin >> scores[i];
    }

    // 통계 계산
    double sum = 0.0;
    double maxScore = scores[0];
    double minScore = scores[0];

    for (int i = 0; i < numStudents; i++) {
        sum += scores[i];
        if (scores[i] > maxScore) maxScore = scores[i];
        if (scores[i] < minScore) minScore = scores[i];
    }

    cout << "\n----- 결과 -----" << endl;
    cout << "합계: " << sum << endl;
    cout << "평균: " << sum / numStudents << endl;
    cout << "최고점: " << maxScore << endl;
    cout << "최저점: " << minScore << endl;

    // 메모리 해제
    delete[] scores;
    scores = nullptr;

    // ===== 4. nullptr 확인 =====
    cout << "\n===== nullptr 확인 =====" << endl;

    int* safePtr = nullptr;

    // nullptr 체크 후 사용
    if (safePtr != nullptr) {
        cout << *safePtr << endl;
    } else {
        cout << "포인터가 nullptr입니다. 안전하게 건너뜁니다." << endl;
    }

    // 할당 후 사용
    safePtr = new int(999);
    if (safePtr != nullptr) {
        cout << "할당 후 값: " << *safePtr << endl;
    }
    delete safePtr;
    safePtr = nullptr;

    cout << "\n모든 동적 메모리가 정상적으로 해제되었습니다." << endl;

    return 0;
}
