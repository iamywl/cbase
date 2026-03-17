/**
 * Project 5: TODO 할 일 관리 앱 - 메인 프로그램
 *
 * 콘솔 기반 메뉴로 할 일을 관리한다.
 *
 * 컴파일: g++ -std=c++17 -o todo main.cpp todo_manager.cpp
 * 실행:   ./todo
 */

#include "todo_manager.h"
#include <iostream>
#include <string>
#include <limits>
using namespace std;

// 입력 버퍼 정리
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// 정수 입력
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
void printMenu() {
    cout << "\n  ╔══════════════════════════════════════╗" << endl;
    cout << "  ║         TODO 할 일 관리 앱           ║" << endl;
    cout << "  ╠══════════════════════════════════════╣" << endl;
    cout << "  ║  1. 할 일 추가                       ║" << endl;
    cout << "  ║  2. 할 일 목록 보기                  ║" << endl;
    cout << "  ║  3. 할 일 완료/미완료 토글            ║" << endl;
    cout << "  ║  4. 할 일 삭제                       ║" << endl;
    cout << "  ║  5. 할 일 검색                       ║" << endl;
    cout << "  ║  6. 우선순위별 정렬 보기              ║" << endl;
    cout << "  ║  7. 완료된 항목 정리 (삭제)           ║" << endl;
    cout << "  ║  8. 통계 보기                        ║" << endl;
    cout << "  ║  9. 상세 보기                        ║" << endl;
    cout << "  ║  0. 종료 (자동 저장)                 ║" << endl;
    cout << "  ╚══════════════════════════════════════╝" << endl;
}

int main() {
    // TodoManager 생성 (저장 파일 지정)
    TodoManager manager("todo_data.txt");

    cout << "\n  ============================================" << endl;
    cout << "        TODO 할 일 관리 앱에 오신 것을 환영합니다!" << endl;
    cout << "  ============================================" << endl;

    if (manager.getTotalCount() > 0) {
        cout << "  기존 데이터를 불러왔습니다. ("
             << manager.getTotalCount() << "개 항목, "
             << manager.getIncompleteCount() << "개 미완료)" << endl;
    }

    bool running = true;
    while (running) {
        printMenu();
        int choice = getIntInput("\n  메뉴 선택 > ");

        switch (choice) {
            // ================================================
            // 1. 할 일 추가
            // ================================================
            case 1: {
                cout << "\n  === 할 일 추가 ===" << endl;

                string title = getStringInput("  제목: ");
                if (title.empty()) {
                    cout << "  [오류] 제목을 입력해주세요." << endl;
                    break;
                }

                string desc = getStringInput("  설명 (선택): ");

                cout << "  우선순위 (1: 높음, 2: 보통, 3: 낮음): ";
                int priInput = getIntInput("");
                if (priInput < 1 || priInput > 3) priInput = 2;
                Priority priority = intToPriority(priInput);

                manager.addTodo(title, desc, priority);
                break;
            }

            // ================================================
            // 2. 할 일 목록 보기
            // ================================================
            case 2: {
                cout << "\n  === 할 일 목록 ===" << endl;
                cout << "  보기 옵션:" << endl;
                cout << "    1. 전체 보기" << endl;
                cout << "    2. 미완료만 보기" << endl;
                cout << "    3. 완료된 것만 보기" << endl;
                int opt = getIntInput("  옵션 > ");

                switch (opt) {
                    case 1: manager.printAll(); break;
                    case 2: manager.printIncomplete(); break;
                    case 3: manager.printCompleted(); break;
                    default: manager.printAll(); break;
                }
                break;
            }

            // ================================================
            // 3. 완료/미완료 토글
            // ================================================
            case 3: {
                cout << "\n  === 완료 처리 ===" << endl;
                manager.printAll();
                int id = getIntInput("  완료/미완료 토글할 번호: ");
                manager.toggleComplete(id);
                break;
            }

            // ================================================
            // 4. 할 일 삭제
            // ================================================
            case 4: {
                cout << "\n  === 할 일 삭제 ===" << endl;
                manager.printAll();
                int id = getIntInput("  삭제할 번호: ");

                cout << "  정말 삭제하시겠습니까? (y/n): ";
                string confirm;
                getline(cin, confirm);
                if (confirm == "y" || confirm == "Y") {
                    manager.removeTodo(id);
                } else {
                    cout << "  삭제가 취소되었습니다." << endl;
                }
                break;
            }

            // ================================================
            // 5. 검색
            // ================================================
            case 5: {
                cout << "\n  === 할 일 검색 ===" << endl;
                string keyword = getStringInput("  검색어: ");

                auto results = manager.search(keyword);
                if (results.empty()) {
                    cout << "  \"" << keyword << "\"에 대한 검색 결과가 없습니다." << endl;
                } else {
                    cout << "  검색 결과: " << results.size() << "건" << endl;
                    cout << "  ──────────────────────────────────────" << endl;
                    for (const auto* todo : results) {
                        todo->printShort();
                    }
                    cout << "  ──────────────────────────────────────" << endl;
                }
                break;
            }

            // ================================================
            // 6. 우선순위별 정렬
            // ================================================
            case 6: {
                manager.printByPriority();
                break;
            }

            // ================================================
            // 7. 완료된 항목 정리
            // ================================================
            case 7: {
                cout << "\n  === 완료 항목 정리 ===" << endl;
                int completedCount = manager.getCompletedCount();
                if (completedCount == 0) {
                    cout << "  정리할 완료된 항목이 없습니다." << endl;
                    break;
                }

                cout << "  완료된 항목 " << completedCount
                     << "개를 모두 삭제합니다." << endl;
                cout << "  계속하시겠습니까? (y/n): ";
                string confirm;
                getline(cin, confirm);
                if (confirm == "y" || confirm == "Y") {
                    manager.clearCompleted();
                } else {
                    cout << "  취소되었습니다." << endl;
                }
                break;
            }

            // ================================================
            // 8. 통계
            // ================================================
            case 8: {
                manager.printStats();
                break;
            }

            // ================================================
            // 9. 상세 보기
            // ================================================
            case 9: {
                cout << "\n  === 상세 보기 ===" << endl;
                manager.printAll();
                int id = getIntInput("  상세 보기할 번호: ");
                manager.printDetail(id);
                break;
            }

            // ================================================
            // 0. 종료
            // ================================================
            case 0: {
                cout << "\n  데이터를 저장합니다..." << endl;
                manager.saveToFile();
                cout << "  TODO 앱을 종료합니다. 좋은 하루 되세요!" << endl;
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
