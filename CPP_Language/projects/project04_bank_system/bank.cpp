/**
 * Bank 클래스 구현
 *
 * 계좌 생성, 삭제, 검색, 파일 저장/불러오기를 구현한다.
 * STL vector와 알고리즘을 적극 활용한다.
 */

#include "bank.h"
#include <fstream>
#include <algorithm>
#include <iomanip>

// ============================================================
// private 헬퍼
// ============================================================

// 계좌번호 자동 생성: "1001-0001", "1001-0002", ...
string Bank::generateAccountNumber() {
    string num = to_string(nextAccountId++);
    // 4자리로 맞추기 (0001, 0002, ...)
    while (num.length() < 4) num = "0" + num;
    return "1001-" + num;
}

// 계좌번호로 인덱스 찾기
int Bank::findAccountIndex(const string& accountNumber) const {
    for (size_t i = 0; i < accounts.size(); i++) {
        if (accounts[i].getAccountNumber() == accountNumber) {
            return static_cast<int>(i);
        }
    }
    return -1;  // 없음
}

// ============================================================
// 생성자
// ============================================================

Bank::Bank(string name, string dataFile)
    : bankName(name), nextAccountId(1), dataFile(dataFile) {
    // 저장된 데이터가 있으면 불러오기
    loadFromFile();
}

// ============================================================
// 계좌 관리
// ============================================================

// 계좌 개설
Account* Bank::createAccount(const string& ownerName, int initialDeposit) {
    string accNum = generateAccountNumber();
    accounts.emplace_back(accNum, ownerName, initialDeposit);

    cout << "\n  [계좌 개설 완료]" << endl;
    accounts.back().printInfo();

    return &accounts.back();
}

// 계좌 해지
bool Bank::deleteAccount(const string& accountNumber) {
    int idx = findAccountIndex(accountNumber);
    if (idx == -1) {
        cout << "  [오류] 계좌를 찾을 수 없습니다: " << accountNumber << endl;
        return false;
    }

    // 잔액 확인
    if (accounts[idx].getBalance() > 0) {
        cout << "  [알림] 잔액 " << accounts[idx].getBalance()
             << "원이 남아있습니다." << endl;
        cout << "  정말 해지하시겠습니까? (y/n): ";
        char confirm;
        cin >> confirm;
        if (confirm != 'y' && confirm != 'Y') {
            cout << "  해지가 취소되었습니다." << endl;
            return false;
        }
    }

    string name = accounts[idx].getOwnerName();
    accounts.erase(accounts.begin() + idx);
    cout << "  [해지 완료] " << name << "님의 계좌(" << accountNumber
         << ")가 해지되었습니다." << endl;
    return true;
}

// 계좌번호로 검색 (포인터 반환)
Account* Bank::findAccount(const string& accountNumber) {
    int idx = findAccountIndex(accountNumber);
    if (idx == -1) return nullptr;
    return &accounts[idx];
}

// ============================================================
// 검색
// ============================================================

// 이름으로 검색 (부분 일치)
vector<Account*> Bank::searchByName(const string& name) {
    vector<Account*> results;
    for (auto& acc : accounts) {
        // 이름에 검색어가 포함되어 있으면 결과에 추가
        if (acc.getOwnerName().find(name) != string::npos) {
            results.push_back(&acc);
        }
    }
    return results;
}

// ============================================================
// 조회
// ============================================================

// 전체 계좌 출력
void Bank::printAllAccounts() const {
    cout << "\n  ══════════════════════════════════════" << endl;
    cout << "  " << bankName << " - 전체 계좌 목록" << endl;
    cout << "  ══════════════════════════════════════" << endl;

    if (accounts.empty()) {
        cout << "  등록된 계좌가 없습니다." << endl;
        return;
    }

    cout << "  " << left
         << setw(12) << "계좌번호"
         << setw(10) << "예금주"
         << right << setw(15) << "잔액" << endl;
    cout << "  ──────────────────────────────────────" << endl;

    for (const auto& acc : accounts) {
        cout << "  " << left
             << setw(12) << acc.getAccountNumber()
             << setw(10) << acc.getOwnerName()
             << right << setw(12) << acc.getBalance() << "원" << endl;
    }

    cout << "  ──────────────────────────────────────" << endl;
    cout << "  총 " << accounts.size() << "개 계좌, 총 잔액: "
         << getTotalBalance() << "원" << endl;
}

// 계좌 수
int Bank::getAccountCount() const {
    return static_cast<int>(accounts.size());
}

// 총 잔액
int Bank::getTotalBalance() const {
    int total = 0;
    for (const auto& acc : accounts) {
        total += acc.getBalance();
    }
    return total;
}

// ============================================================
// 파일 입출력
// ============================================================

// 파일에 저장
bool Bank::saveToFile() const {
    ofstream file(dataFile);
    if (!file.is_open()) {
        cout << "  [오류] 파일 저장 실패: " << dataFile << endl;
        return false;
    }

    // 첫 줄: 다음 계좌번호 ID
    file << nextAccountId << endl;

    // 각 계좌 데이터
    for (const auto& acc : accounts) {
        file << acc.serialize() << endl;
    }

    file.close();
    cout << "  [저장 완료] " << accounts.size() << "개 계좌가 저장되었습니다." << endl;
    return true;
}

// 파일에서 불러오기
bool Bank::loadFromFile() {
    ifstream file(dataFile);
    if (!file.is_open()) {
        // 파일이 없으면 새로 시작 (오류 아님)
        return false;
    }

    // 첫 줄: 다음 계좌번호 ID
    file >> nextAccountId;
    file.ignore();  // 개행 문자 무시

    // 각 줄을 읽어 계좌 복원
    string line;
    accounts.clear();
    while (getline(file, line)) {
        if (!line.empty()) {
            accounts.push_back(Account::deserialize(line));
        }
    }

    file.close();
    return true;
}

// ============================================================
// 기타
// ============================================================

string Bank::getBankName() const { return bankName; }
