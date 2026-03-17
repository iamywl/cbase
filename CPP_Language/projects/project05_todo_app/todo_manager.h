#ifndef TODO_MANAGER_H
#define TODO_MANAGER_H

/**
 * TodoManager 클래스 선언
 *
 * Todo 항목들을 관리하는 클래스이다.
 * STL vector, algorithm을 활용하여
 * 추가, 삭제, 검색, 정렬, 파일 저장 등을 수행한다.
 */

#include "todo.h"
#include <vector>
#include <string>

class TodoManager {
private:
    vector<Todo> todos;    // 할 일 목록
    int nextId;            // 다음 ID
    string dataFile;       // 저장 파일 경로

    // ID로 인덱스 찾기 (없으면 -1)
    int findIndexById(int id) const;

public:
    // 생성자
    TodoManager(string dataFile = "todo_data.txt");

    // --- 할 일 관리 ---
    void addTodo(const string& title, const string& desc, Priority priority);
    bool removeTodo(int id);
    bool toggleComplete(int id);

    // --- 조회 ---
    void printAll() const;                           // 전체 목록
    void printByPriority() const;                    // 우선순위별 정렬
    void printCompleted() const;                     // 완료된 항목만
    void printIncomplete() const;                    // 미완료 항목만
    void printDetail(int id) const;                  // 상세 보기

    // --- 검색 ---
    vector<const Todo*> search(const string& keyword) const;

    // --- 정리 ---
    int clearCompleted();  // 완료된 항목 모두 삭제, 삭제 수 반환

    // --- 통계 ---
    void printStats() const;

    // --- 파일 입출력 ---
    bool saveToFile() const;
    bool loadFromFile();

    // --- 기타 ---
    int getTotalCount() const;
    int getCompletedCount() const;
    int getIncompleteCount() const;
};

#endif // TODO_MANAGER_H
