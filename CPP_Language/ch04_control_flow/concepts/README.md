# 제4장: 제어문

## 4.1 조건문

C++의 조건문은 C와 동일하다.

### if-else 문

```cpp
int score = 85;

if (score >= 90) {
    cout << "A 학점" << endl;
} else if (score >= 80) {
    cout << "B 학점" << endl;
} else if (score >= 70) {
    cout << "C 학점" << endl;
} else {
    cout << "F 학점" << endl;
}
```

### C++17: if문 초기화 구문

C++17에서는 `if`문 안에서 변수를 선언과 동시에 사용할 수 있다.

```cpp
// C++17 if문 초기화
if (int x = getValue(); x > 0) {
    cout << x << "는 양수" << endl;
}
// x는 if문 밖에서 사용 불가 (범위 제한)
```

### switch 문

```cpp
int choice;
cin >> choice;

switch (choice) {
    case 1:
        cout << "메뉴 1 선택" << endl;
        break;
    case 2:
        cout << "메뉴 2 선택" << endl;
        break;
    default:
        cout << "잘못된 선택" << endl;
        break;
}
```

---

## 4.2 반복문

### for 문 (C 스타일)

```cpp
for (int i = 0; i < 10; i++) {
    cout << i << " ";
}
```

### while 문

```cpp
int count = 0;
while (count < 5) {
    cout << count << " ";
    count++;
}
```

### do-while 문

```cpp
int num;
do {
    cout << "양수를 입력하세요: ";
    cin >> num;
} while (num <= 0);  // 양수가 입력될 때까지 반복
```

---

## 4.3 범위 기반 for 문 (Range-based for, C++11)

C++11에서 도입된 **범위 기반 for 문**은 컨테이너(배열, 벡터 등)의 모든 요소를 순회할 때 매우 편리하다.

### 기본 문법

```cpp
for (자료형 변수명 : 컨테이너) {
    // 반복할 코드
}
```

### 배열에서의 사용

```cpp
int numbers[] = {10, 20, 30, 40, 50};

// 기존 C 스타일
for (int i = 0; i < 5; i++) {
    cout << numbers[i] << " ";
}

// 범위 기반 for문 (C++11)
for (int num : numbers) {
    cout << num << " ";
}
```

### auto와 함께 사용

```cpp
int scores[] = {95, 87, 72, 100, 63};

// auto로 타입 추론
for (auto score : scores) {
    cout << score << " ";
}
```

### 참조로 요소 수정

```cpp
int values[] = {1, 2, 3, 4, 5};

// 값 복사 (원본 변경 안 됨)
for (int v : values) {
    v *= 2;  // 복사본만 변경
}

// 참조 사용 (원본 변경됨)
for (int& v : values) {
    v *= 2;  // 원본이 2배로 변경됨
}

// const 참조 (읽기 전용, 불필요한 복사 방지)
for (const auto& v : values) {
    cout << v << " ";
}
```

### 문자열에서의 사용

```cpp
string text = "Hello";

for (char c : text) {
    cout << c << " ";  // H e l l o
}
```

---

## 4.4 break와 continue

C와 동일하게 사용한다.

```cpp
// break: 반복문 즉시 탈출
for (int i = 0; i < 10; i++) {
    if (i == 5) break;
    cout << i << " ";  // 0 1 2 3 4
}

// continue: 현재 반복 건너뛰기
for (int i = 0; i < 10; i++) {
    if (i % 2 == 0) continue;
    cout << i << " ";  // 1 3 5 7 9
}
```
