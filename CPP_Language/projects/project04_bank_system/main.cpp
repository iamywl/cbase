/**
 * Project 4: 은행 계좌 관리 시스템 - 메인 프로그램
 *
 * 메뉴 기반 인터페이스로 은행 시스템을 운영한다.
 *
 * 컴파일: g++ -std=c++17 -o bank main.cpp account.cpp bank.cpp
 * 실행:   ./bank
 */

#include "bank.h"
#include <iostream>
#include <string>
#include <limits>   // numeric_limits
using namespace std;

// 입력 버퍼 정리
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// 정수 입력 (유효성 검사 포함)
int getIntInput(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clearInput();
            return value;
        }
        cout << "  [오류] 숫자를 입력해주세요." << endl;
        clearInput();
    }
}

// 문자열 입력
string getStringInput(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

// 메뉴 출력
void printMenu(const string& bankName) {
    cout << "\n  ╔══════════════════════════════════════╗" << endl;
    cout << "  ║   " << bankName << " - 계좌 관리 시스템" << endl;
    cout << "  ╠══════════════════════════════════════╣" << endl;
    cout << "  ║  1. 계좌 개설                        ║" << endl;
    cout << "  ║  2. 입금                             ║" << endl;
    cout << "  ║  3. 출금                             ║" << endl;
    cout << "  ║  4. 잔액 조회                        ║" << endl;
    cout << "  ║  5. 계좌 이체                        ║" << endl;
    cout << "  ║  6. 전체 계좌 조회                   ║" << endl;
    cout << "  ║  7. 계좌 검색 (이름)                 ║" << endl;
    cout << "  ║  8. 계좌 해지                        ║" << endl;
    cout << "  ║  9. 거래 내역 조회                   ║" << endl;
    cout << "  ║  0. 종료 (자동 저장)                 ║" << endl;
    cout << "  ╚══════════════════════════════════════╝" << endl;
}

int main() {
    // 은행 생성 (저장 파일 경로 지정)
    Bank bank("C++ 은행", "bank_data.txt");

    cout << "\n  ============================================" << endl;
    cout << "     " << bank.getBankName() << "에 오신 것을 환영합니다!" << endl;
    cout << "  ============================================" << endl;

    if (bank.getAccountCount() > 0) {
        cout << "  기존 데이터를 불러왔습니다. ("
             << bank.getAccountCount() << "개 계좌)" << endl;
    }

    bool running = true;
    while (running) {
        printMenu(bank.getBankName());
        int choice = getIntInput("\n  메뉴 선택 > ");

        switch (choice) {
            // ================================================
            // 1. 계좌 개설
            // ================================================
            case 1: {
                cout << "\n  === 계좌 개설 ===" << endl;
                string name = getStringInput("  예금주 이름: ");
                if (name.empty()) {
                    cout << "  [오류] 이름을 입력해주세요." << endl;
                    break;
                }
                int deposit = getIntInput("  초기 입금액 (0원 가능): ");
                bank.createAccount(name, deposit);
                break;
            }

            // ================================================
            // 2. 입금
            // ================================================
            case 2: {
                cout << "\n  === 입금 ===" << endl;
                string accNum = getStringInput("  계좌번호: ");
                Account* acc = bank.findAccount(accNum);
                if (!acc) {
                    cout << "  [오류] 계좌를 찾을 수 없습니다." << endl;
                    break;
                }
                cout << "  계좌: " << *acc << endl;
                int amount = getIntInput("  입금액: ");
                acc->deposit(amount);
                break;
            }

            // ================================================
            // 3. 출금
            // ================================================
            case 3: {
                cout << "\n  === 출금 ===" << endl;
                string accNum = getStringInput("  계좌번호: ");
                Account* acc = bank.findAccount(accNum);
                if (!acc) {
                    cout << "  [오류] 계좌를 찾을 수 없습니다." << endl;
                    break;
                }
                cout << "  계좌: " << *acc << endl;
                int amount = getIntInput("  출금액: ");
                acc->withdraw(amount);
                break;
            }

            // ================================================
            // 4. 잔액 조회
            // ================================================
            case 4: {
                cout << "\n  === 잔액 조회 ===" << endl;
                string accNum = getStringInput("  계좌번호: ");
                Account* acc = bank.findAccount(accNum);
                if (!acc) {
                    cout << "  [오류] 계좌를 찾을 수 없습니다." << endl;
                    break;
                }
                acc->printInfo();
                break;
            }

            // ================================================
            // 5. 계좌 이체
            // ================================================
            case 5: {
                cout << "\n  === 계좌 이체 ===" << endl;
                string fromNum = getStringInput("  보내는 계좌번호: ");
                Account* from = bank.findAccount(fromNum);
                if (!from) {
                    cout << "  [오류] 보내는 계좌를 찾을 수 없습니다." << endl;
                    break;
                }
                cout << "  보내는 계좌: " << *from << endl;

                string toNum = getStringInput("  받는 계좌번호: ");
                Account* to = bank.findAccount(toNum);
                if (!to) {
                    cout << "  [오류] 받는 계좌를 찾을 수 없습니다." << endl;
                    break;
                }
                cout << "  받는 계좌: " << *to << endl;

                int amount = getIntInput("  이체 금액: ");
                from->transferTo(*to, amount);
                break;
            }

            // ================================================
            // 6. 전체 계좌 조회
            // ================================================
            case 6: {
                bank.printAllAccounts();
                break;
            }

            // ================================================
            // 7. 계좌 검색 (이름)
            // ================================================
            case 7: {
                cout << "\n  === 계좌 검색 ===" << endl;
                string name = getStringInput("  검색할 이름: ");
                auto results = bank.searchByName(name);

                if (results.empty()) {
                    cout << "  \"" << name << "\"에 대한 검색 결과가 없습니다." << endl;
                } else {
                    cout << "  검색 결과: " << results.size() << "건" << endl;
                    for (auto* acc : results) {
                        cout << "    " << *acc << endl;
                    }
                }
                break;
            }

            // ================================================
            // 8. 계좌 해지
            // ================================================
            case 8: {
                cout << "\n  === 계좌 해지 ===" << endl;
                string accNum = getStringInput("  해지할 계좌번호: ");
                bank.deleteAccount(accNum);
                break;
            }

            // ================================================
            // 9. 거래 내역 조회
            // ================================================
            case 9: {
                cout << "\n  === 거래 내역 ===" << endl;
                string accNum = getStringInput("  계좌번호: ");
                Account* acc = bank.findAccount(accNum);
                if (!acc) {
                    cout << "  [오류] 계좌를 찾을 수 없습니다." << endl;
                    break;
                }
                acc->printHistory();
                break;
            }

            // ================================================
            // 0. 종료
            // ================================================
            case 0: {
                cout << "\n  데이터를 저장합니다..." << endl;
                bank.saveToFile();
                cout << "  " << bank.getBankName()
                     << "을 이용해주셔서 감사합니다!" << endl;
                running = false;
                break;
            }

            default:
                cout << "  [오류] 올바른 메뉴 번호를 입력해주세요. (0-9)" << endl;
                break;
        }
    }

    return 0;
}
