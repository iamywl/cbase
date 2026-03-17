/**
 * Account 클래스 구현
 *
 * 계좌의 입금, 출금, 이체, 거래 내역 관리를 구현한다.
 */

#include "account.h"
#include <sstream>
#include <iomanip>

// ============================================================
// Transaction 구조체
// ============================================================
string Transaction::toString() const {
    return "[" + timestamp + "] " + type + " " + to_string(amount) +
           "원 → 잔액: " + to_string(balanceAfter) + "원" +
           (memo.empty() ? "" : " (" + memo + ")");
}

// ============================================================
// Account 클래스 - private 헬퍼
// ============================================================

// 현재 시간을 "YYYY-MM-DD HH:MM:SS" 형식으로 반환
string Account::getCurrentTime() {
    time_t now = time(nullptr);
    struct tm* t = localtime(&now);
    char buf[20];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", t);
    return string(buf);
}

// 거래 내역 추가
void Account::addTransaction(const string& type, int amount, const string& memo) {
    Transaction tx;
    tx.type = type;
    tx.amount = amount;
    tx.balanceAfter = balance;
    tx.timestamp = getCurrentTime();
    tx.memo = memo;
    history.push_back(tx);
}

// ============================================================
// Account 클래스 - 생성자
// ============================================================
Account::Account(string accNum, string name, int initialDeposit)
    : accountNumber(accNum), ownerName(name), balance(0) {
    createdDate = getCurrentTime();

    if (initialDeposit > 0) {
        balance = initialDeposit;
        addTransaction("개설입금", initialDeposit);
    }
}

// ============================================================
// Account 클래스 - 기본 동작
// ============================================================

// 입금
bool Account::deposit(int amount) {
    if (amount <= 0) {
        cout << "  [오류] 입금액은 양수여야 합니다." << endl;
        return false;
    }

    balance += amount;
    addTransaction("입금", amount);

    cout << "  [입금 완료] " << amount << "원 입금" << endl;
    cout << "  현재 잔액: " << balance << "원" << endl;
    return true;
}

// 출금
bool Account::withdraw(int amount) {
    if (amount <= 0) {
        cout << "  [오류] 출금액은 양수여야 합니다." << endl;
        return false;
    }

    if (amount > balance) {
        cout << "  [오류] 잔액이 부족합니다!" << endl;
        cout << "  요청: " << amount << "원, 잔액: " << balance << "원" << endl;
        return false;
    }

    balance -= amount;
    addTransaction("출금", amount);

    cout << "  [출금 완료] " << amount << "원 출금" << endl;
    cout << "  현재 잔액: " << balance << "원" << endl;
    return true;
}

// 이체
bool Account::transferTo(Account& target, int amount) {
    if (amount <= 0) {
        cout << "  [오류] 이체액은 양수여야 합니다." << endl;
        return false;
    }

    if (amount > balance) {
        cout << "  [오류] 잔액이 부족합니다!" << endl;
        cout << "  요청: " << amount << "원, 잔액: " << balance << "원" << endl;
        return false;
    }

    // 보내는 쪽
    balance -= amount;
    addTransaction("이체(보냄)", amount,
                   target.ownerName + "(" + target.accountNumber + ")");

    // 받는 쪽
    target.balance += amount;
    target.addTransaction("이체(받음)", amount,
                          ownerName + "(" + accountNumber + ")");

    cout << "  [이체 완료]" << endl;
    cout << "  " << ownerName << " → " << target.ownerName
         << " : " << amount << "원" << endl;
    cout << "  보낸 후 잔액: " << balance << "원" << endl;
    return true;
}

// ============================================================
// Account 클래스 - 조회
// ============================================================

string Account::getAccountNumber() const { return accountNumber; }
string Account::getOwnerName() const { return ownerName; }
int Account::getBalance() const { return balance; }
string Account::getCreatedDate() const { return createdDate; }

// ============================================================
// Account 클래스 - 거래 내역
// ============================================================

void Account::printHistory() const {
    cout << "  ┌── 거래 내역: " << accountNumber
         << " (" << ownerName << ") ──┐" << endl;

    if (history.empty()) {
        cout << "  │  거래 내역이 없습니다." << endl;
    } else {
        for (const auto& tx : history) {
            cout << "  │  " << tx.toString() << endl;
        }
    }
    cout << "  └─────────────────────────────────┘" << endl;
}

const vector<Transaction>& Account::getHistory() const {
    return history;
}

// ============================================================
// Account 클래스 - 정보 출력
// ============================================================

void Account::printInfo() const {
    cout << "  ┌──────────────────────────────┐" << endl;
    cout << "  │ 계좌번호: " << accountNumber << endl;
    cout << "  │ 예금주:   " << ownerName << endl;
    cout << "  │ 잔액:     " << balance << "원" << endl;
    cout << "  │ 개설일:   " << createdDate << endl;
    cout << "  │ 거래횟수: " << history.size() << "건" << endl;
    cout << "  └──────────────────────────────┘" << endl;
}

// 스트림 연산자
ostream& operator<<(ostream& os, const Account& acc) {
    os << "[" << acc.accountNumber << "] " << acc.ownerName
       << " - 잔액: " << acc.balance << "원";
    return os;
}

// ============================================================
// Account 클래스 - 직렬화 (파일 저장용)
// ============================================================

string Account::serialize() const {
    // 형식: 계좌번호|이름|잔액|개설일
    return accountNumber + "|" + ownerName + "|" +
           to_string(balance) + "|" + createdDate;
}

Account Account::deserialize(const string& data) {
    // "|"로 구분된 문자열을 파싱
    stringstream ss(data);
    string accNum, name, balStr, date;

    getline(ss, accNum, '|');
    getline(ss, name, '|');
    getline(ss, balStr, '|');
    getline(ss, date, '|');

    Account acc(accNum, name, 0);
    acc.balance = stoi(balStr);
    acc.createdDate = date;
    return acc;
}
