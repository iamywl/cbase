# 제7장: 포인터

## 7.1 포인터 복습 (C와 동일)

포인터는 메모리 주소를 저장하는 변수이다.

```cpp
int num = 42;
int* ptr = &num;  // num의 주소를 저장

cout << "num의 값: " << num << endl;      // 42
cout << "num의 주소: " << &num << endl;    // 0x7fff...
cout << "ptr의 값: " << ptr << endl;       // 0x7fff... (주소)
cout << "*ptr: " << *ptr << endl;          // 42 (역참조)
```

### nullptr (C++11)

C에서는 `NULL`(정수 0)을 사용했지만, C++11부터는 **`nullptr`**을 사용한다.
`nullptr`은 포인터 타입 전용이므로 더 안전하다.

```cpp
int* ptr = nullptr;  // 아무것도 가리키지 않는 포인터

if (ptr == nullptr) {
    cout << "포인터가 초기화되지 않았습니다." << endl;
}

// NULL 대신 nullptr 사용 권장
// int* p = NULL;      // C 스타일 (비권장)
// int* p = nullptr;   // C++ 스타일 (권장)
```

---

## 7.2 new와 delete (동적 메모리 관리)

C에서는 `malloc/free`를 사용했지만, C++에서는 **`new`와 `delete`**를 사용한다.

### 단일 변수

```cpp
// 동적 할당
int* ptr = new int;       // int 크기의 메모리 할당
*ptr = 42;

int* ptr2 = new int(100); // 할당과 동시에 초기화

cout << *ptr << endl;      // 42
cout << *ptr2 << endl;     // 100

// 메모리 해제
delete ptr;
delete ptr2;

ptr = nullptr;   // 해제 후 nullptr로 설정하는 것이 좋은 습관
ptr2 = nullptr;
```

### 배열

```cpp
// 동적 배열 할당
int* arr = new int[5];    // int 5개 크기의 배열 할당

for (int i = 0; i < 5; i++) {
    arr[i] = (i + 1) * 10;
}

// 메모리 해제 (배열은 delete[] 사용!)
delete[] arr;
arr = nullptr;
```

### malloc/free vs new/delete

| 특징 | `malloc/free` | `new/delete` |
|------|--------------|-------------|
| 언어 | C, C++ | C++ 전용 |
| 반환형 | `void*` (캐스팅 필요) | 정확한 타입의 포인터 |
| 초기화 | 초기화 안 됨 | 생성자 호출 가능 |
| 크기 계산 | `sizeof` 필요 | 자동 계산 |
| 객체 지원 | 생성자/소멸자 미호출 | 생성자/소멸자 자동 호출 |

```cpp
// C 스타일 (비권장)
int* p1 = (int*)malloc(sizeof(int));
*p1 = 42;
free(p1);

// C++ 스타일 (권장)
int* p2 = new int(42);
delete p2;
```

---

## 7.3 스마트 포인터 (Smart Pointer, C++11)

`new/delete`를 직접 사용하면 **메모리 누수(memory leak)**의 위험이 있다.
스마트 포인터는 자동으로 메모리를 해제해주는 포인터 래퍼이다.

`<memory>` 헤더를 포함해야 한다.

### unique_ptr

**하나의 소유자만 허용**하는 스마트 포인터이다. 가장 많이 사용된다.

```cpp
#include <memory>

// unique_ptr 생성 (C++14의 make_unique 권장)
unique_ptr<int> ptr = make_unique<int>(42);

cout << *ptr << endl;  // 42

// 범위를 벗어나면 자동으로 메모리 해제 (delete 불필요!)

// 소유권 이전 (복사 불가, 이동만 가능)
unique_ptr<int> ptr2 = move(ptr);
// 이후 ptr은 nullptr이 됨
```

### shared_ptr

**여러 소유자가 공유**할 수 있는 스마트 포인터이다. 참조 카운트로 관리된다.

```cpp
shared_ptr<int> sp1 = make_shared<int>(100);
shared_ptr<int> sp2 = sp1;  // 공유 (참조 카운트: 2)

cout << sp1.use_count() << endl;  // 2

sp1.reset();  // sp1 해제 (참조 카운트: 1)
// sp2가 남아있으므로 메모리는 아직 유지

// sp2도 범위를 벗어나면 자동 해제
```

### 스마트 포인터 선택 가이드

| 상황 | 사용할 스마트 포인터 |
|------|-------------------|
| 단독 소유 | `unique_ptr` (기본 선택) |
| 공유 소유 | `shared_ptr` |
| 순환 참조 방지 | `weak_ptr` (고급) |

> **중요**: 현대 C++에서는 `new/delete`를 직접 사용하지 않고, **스마트 포인터를 사용하는 것이 강력히 권장**된다.

---

## 7.4 포인터 사용 시 주의사항

1. **초기화하지 않은 포인터 사용 금지**: 반드시 초기화(`nullptr` 또는 유효한 주소)
2. **dangling pointer 주의**: `delete` 후 포인터를 `nullptr`로 설정
3. **이중 해제 금지**: 이미 해제한 메모리를 다시 `delete`하지 않기
4. **배열은 `delete[]` 사용**: `new[]`로 할당했으면 반드시 `delete[]`로 해제
5. **가능하면 스마트 포인터 사용**: 수동 메모리 관리 최소화
