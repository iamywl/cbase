# Chapter 14 연습문제: 템플릿

## 문제 1: 범용 정렬 함수 (기초)

버블 정렬을 템플릿으로 구현하도록 한다.

**요구사항:**
- `template<typename T> void bubbleSort(T arr[], int size)`
- 오름차순/내림차순 선택 가능 (두 번째 템플릿 또는 매개변수)
- `int`, `double`, `string` 배열에 대해 모두 동작

```cpp
int nums[] = {5, 2, 8, 1, 9};
bubbleSort(nums, 5);
// 결과: {1, 2, 5, 8, 9}

string names[] = {"Charlie", "Alice", "Bob"};
bubbleSort(names, 3);
// 결과: {"Alice", "Bob", "Charlie"}
```

---

## 문제 2: Queue 클래스 템플릿 (중급)

FIFO(First In, First Out) 큐를 클래스 템플릿으로 구현하도록 한다.

**요구사항:**
- `template<typename T> class Queue`
- `enqueue(const T& value)`: 뒤에 추가
- `dequeue()`: 앞에서 제거 및 반환
- `front()`: 맨 앞 요소 확인
- `isEmpty()`, `size()`, `print()`
- 예외 처리: 빈 큐에서 dequeue/front 시도 시

**활용 예시:** 프린터 대기열 시뮬레이션
```cpp
Queue<string> printer("프린터");
printer.enqueue("문서1.pdf");
printer.enqueue("사진.jpg");
printer.enqueue("보고서.docx");

while (!printer.isEmpty()) {
    cout << "인쇄 중: " << printer.dequeue() << endl;
}
```

---

## 문제 3: Matrix 클래스 템플릿 (고급)

행렬 클래스를 템플릿으로 구현하도록 한다.

**요구사항:**
- `template<typename T, int ROWS, int COLS> class Matrix`
- `operator+`: 행렬 덧셈
- `operator*`: 행렬 곱셈 (크기 호환 검사)
- `operator()`: 요소 접근 `m(i, j)`
- `transpose()`: 전치 행렬 반환
- `print()`: 행렬 출력

```cpp
Matrix<int, 2, 3> a;
Matrix<int, 3, 2> b;
// ... 값 설정 ...
auto c = a * b;    // Matrix<int, 2, 2>
c.print();
```

**힌트:** 행렬 곱셈 결과의 크기는 `<T, ROWS_A, COLS_B>`

---

## 문제 4: SmartPointer 구현 (고급)

간단한 스마트 포인터를 템플릿으로 구현하도록 한다 (`unique_ptr` 흉내).

**요구사항:**
- `template<typename T> class SmartPtr`
- 생성자에서 `new`로 할당된 포인터를 받음
- 소멸자에서 자동으로 `delete`
- 복사 금지 (복사 생성자/대입 연산자 삭제)
- 이동 생성자/이동 대입 연산자 구현
- `operator*`: 역참조
- `operator->`: 멤버 접근
- `get()`: 원시 포인터 반환
- `reset()`: 기존 메모리 해제 후 새 포인터 설정

```cpp
SmartPtr<int> p1(new int(42));
cout << *p1;   // 42

SmartPtr<string> p2(new string("hello"));
cout << p2->length();  // 5

SmartPtr<int> p3 = move(p1);  // 이동
// p1은 이제 nullptr
```

---

## 난이도 가이드

| 문제 | 난이도 | 핵심 개념 |
|------|--------|----------|
| 1번 | ★☆☆ | 함수 템플릿, 배열 처리 |
| 2번 | ★★☆ | 클래스 템플릿, FIFO |
| 3번 | ★★★ | 비타입 매개변수, 행렬 연산 |
| 4번 | ★★★ | 이동 의미론, 연산자 오버로딩 |
