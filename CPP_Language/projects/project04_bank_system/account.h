#ifndef ACCOUNT_H
#define ACCOUNT_H

/**
 * Account 클래스 선언
 *
 * 은행 계좌를 나타내는 클래스이다.
 * 캡슐화: 잔액(balance)은 private으로 보호하고,
 * 입금/출금 함수를 통해서만 변경할 수 있다.
 */

#include <string>
#include <vector>
#include <iostream>
#include <ctime>

using namespace std;

// 거래 내역 구조체
struct Transaction {
    string type;        // "입금", "출금", "이체(보냄)", "이체(받음)"
    int amount;         // 금액
    int balanceAfter;   // 거래 후 잔액
    string timestamp;   // 시간
    string memo;        // 메모 (이체 시 상대 계좌 등)

    // 문자열로 변환 (저장용)
    string toString() const;
};

class Account {
private:
    string accountNumber;         // 계좌번호 (예: "1001-0001")
    string ownerName;             // 예금주 이름
    int balance;                  // 잔액 (원)
    string createdDate;           // 개설일
    vector<Transaction> history;  // 거래 내역

    // 현재 시간 문자열 반환 (내부 헬퍼)
    static string getCurrentTime();

    // 거래 내역 추가 (내부 헬퍼)
    void addTransaction(const string& type, int amount, const string& memo = "");

public:
    // --- 생성자 ---
    Account(string accNum, string name, int initialDeposit = 0);

    // --- 기본 동작 ---
    bool deposit(int amount);               // 입금
    bool withdraw(int amount);              // 출금
    bool transferTo(Account& target, int amount);  // 이체

    // --- 조회 (const: 데이터 변경 안 함) ---
    string getAccountNumber() const;
    string getOwnerName() const;
    int getBalance() const;
    string getCreatedDate() const;

    // --- 거래 내역 ---
    void printHistory() const;              // 거래 내역 출력
    const vector<Transaction>& getHistory() const;

    // --- 정보 출력 ---
    void printInfo() const;

    // --- 스트림 연산자 오버로딩 ---
    friend ostream& operator<<(ostream& os, const Account& acc);

    // --- 파일 저장/불러오기 ---
    string serialize() const;                     // 데이터를 문자열로 변환
    static Account deserialize(const string& data); // 문자열에서 객체 복원
};

#endif // ACCOUNT_H
