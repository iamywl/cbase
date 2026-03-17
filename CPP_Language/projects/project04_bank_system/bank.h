#ifndef BANK_H
#define BANK_H

/**
 * Bank 클래스 선언
 *
 * 여러 계좌를 관리하는 은행 클래스이다.
 * STL vector를 사용하여 계좌 목록을 관리한다.
 */

#include "account.h"
#include <vector>
#include <string>

class Bank {
private:
    string bankName;              // 은행 이름
    vector<Account> accounts;     // 계좌 목록
    int nextAccountId;            // 다음 계좌번호 생성용
    string dataFile;              // 저장 파일 경로

    // 계좌번호 생성 (내부 헬퍼)
    string generateAccountNumber();

    // 인덱스로 계좌 찾기 (내부 헬퍼, 없으면 -1 반환)
    int findAccountIndex(const string& accountNumber) const;

public:
    // 생성자
    Bank(string name = "C++ 은행", string dataFile = "bank_data.txt");

    // --- 계좌 관리 ---
    Account* createAccount(const string& ownerName, int initialDeposit = 0);
    bool deleteAccount(const string& accountNumber);
    Account* findAccount(const string& accountNumber);

    // --- 검색 ---
    vector<Account*> searchByName(const string& name);

    // --- 조회 ---
    void printAllAccounts() const;
    int getAccountCount() const;
    int getTotalBalance() const;

    // --- 파일 입출력 ---
    bool saveToFile() const;
    bool loadFromFile();

    // --- 은행 이름 ---
    string getBankName() const;
};

#endif // BANK_H
