# Chapter 15: STL (Standard Template Library)

## 15.1 STL 개요

STL은 C++ 표준 라이브러리에 포함된 **템플릿 기반 자료구조와 알고리즘 모음**이다.

### STL의 3대 구성 요소

```
┌─────────────────────────────────────────────┐
│                    STL                       │
│                                             │
│  ┌──────────┐  ┌──────────┐  ┌──────────┐  │
│  │ 컨테이너  │  │  반복자   │  │ 알고리즘  │  │
│  │Container │  │ Iterator │  │Algorithm │  │
│  │          │  │          │  │          │  │
│  │ 데이터를  │──│ 컨테이너를│──│ 반복자를  │  │
│  │ 저장     │  │ 순회     │  │ 통해 처리 │  │
│  └──────────┘  └──────────┘  └──────────┘  │
└─────────────────────────────────────────────┘
```

---

## 15.2 컨테이너 (Container)

### 순차 컨테이너

| 컨테이너 | 설명 | 헤더 | 특징 |
|---------|------|------|------|
| `vector` | 동적 배열 | `<vector>` | 랜덤 접근 O(1), 뒤 삽입/삭제 O(1) |
| `deque` | 양방향 큐 | `<deque>` | 앞/뒤 삽입/삭제 O(1) |
| `list` | 이중 연결 리스트 | `<list>` | 어디서나 삽입/삭제 O(1) |
| `array` | 고정 배열 | `<array>` | 크기 고정, 가장 빠름 |

### 연관 컨테이너

| 컨테이너 | 설명 | 헤더 | 특징 |
|---------|------|------|------|
| `set` | 정렬된 집합 | `<set>` | 중복 없음, 자동 정렬 |
| `map` | 키-값 쌍 | `<map>` | 키 기준 정렬 |
| `multiset` | 중복 허용 집합 | `<set>` | 중복 허용 |
| `multimap` | 중복 키 맵 | `<map>` | 같은 키 여러 값 |

### 컨테이너 어댑터

| 컨테이너 | 설명 | 헤더 |
|---------|------|------|
| `stack` | LIFO 스택 | `<stack>` |
| `queue` | FIFO 큐 | `<queue>` |
| `priority_queue` | 우선순위 큐 | `<queue>` |

### 비정렬 연관 컨테이너 (C++11)

| 컨테이너 | 설명 | 헤더 | 특징 |
|---------|------|------|------|
| `unordered_set` | 해시 집합 | `<unordered_set>` | O(1) 평균 검색 |
| `unordered_map` | 해시 맵 | `<unordered_map>` | O(1) 평균 검색 |

---

## 15.3 주요 컨테이너 상세

### vector (가장 많이 사용!)

```cpp
#include <vector>

vector<int> v;             // 빈 벡터
vector<int> v(5);          // 크기 5, 모두 0
vector<int> v(5, 10);      // 크기 5, 모두 10
vector<int> v = {1, 2, 3}; // 초기화 리스트

// 주요 연산
v.push_back(4);            // 뒤에 추가
v.pop_back();              // 뒤에서 제거
v[0];                      // 인덱스 접근 (범위 검사 X)
v.at(0);                   // 인덱스 접근 (범위 검사 O)
v.size();                  // 크기
v.empty();                 // 비어있는지
v.clear();                 // 모두 제거
v.front();                 // 첫 요소
v.back();                  // 마지막 요소
```

### map (키-값 저장)

```cpp
#include <map>

map<string, int> scores;

// 삽입
scores["김철수"] = 95;
scores["이영희"] = 88;
scores.insert({"박민수", 92});

// 검색
if (scores.find("김철수") != scores.end()) {
    cout << scores["김철수"];  // 95
}

if (scores.count("홍길동") == 0) {
    cout << "없음!";
}

// 순회 (키 기준 자동 정렬)
for (auto& [name, score] : scores) {
    cout << name << ": " << score << endl;
}
```

### set (중복 없는 집합)

```cpp
#include <set>

set<int> s = {3, 1, 4, 1, 5};  // {1, 3, 4, 5} (중복 제거, 자동 정렬)

s.insert(2);     // {1, 2, 3, 4, 5}
s.erase(3);      // {1, 2, 4, 5}
s.count(4);      // 1 (존재)
s.count(3);      // 0 (없음)
```

### stack / queue

```cpp
#include <stack>
#include <queue>

// 스택 (LIFO)
stack<int> st;
st.push(1); st.push(2); st.push(3);
st.top();   // 3
st.pop();   // 3 제거

// 큐 (FIFO)
queue<int> q;
q.push(1); q.push(2); q.push(3);
q.front();  // 1
q.pop();    // 1 제거
```

---

## 15.4 반복자 (Iterator)

반복자는 컨테이너의 **요소를 가리키는 포인터 같은 객체**이다.

### 반복자 종류

```
begin()                          end()
  ↓                                ↓
  [1]  [2]  [3]  [4]  [5]  [ ]
                                  ↑ end()는 마지막 다음을 가리킴
```

### 사용법

```cpp
vector<int> v = {10, 20, 30, 40, 50};

// 방법 1: 반복자 직접 사용
for (vector<int>::iterator it = v.begin(); it != v.end(); ++it) {
    cout << *it << " ";  // 역참조로 값 접근
}

// 방법 2: auto 사용 (권장)
for (auto it = v.begin(); it != v.end(); ++it) {
    cout << *it << " ";
}

// 방법 3: 범위 기반 for문 (가장 간단)
for (const auto& val : v) {
    cout << val << " ";
}

// 역방향 반복자
for (auto rit = v.rbegin(); rit != v.rend(); ++rit) {
    cout << *rit << " ";  // 50 40 30 20 10
}
```

---

## 15.5 알고리즘 (Algorithm)

`<algorithm>` 헤더에 있는 함수들은 반복자를 통해 컨테이너를 처리한다.

### 정렬

```cpp
#include <algorithm>

vector<int> v = {5, 2, 8, 1, 9};

sort(v.begin(), v.end());              // 오름차순: 1 2 5 8 9
sort(v.begin(), v.end(), greater<>());  // 내림차순: 9 8 5 2 1

// 사용자 정의 비교
sort(v.begin(), v.end(), [](int a, int b) {
    return a > b;  // 내림차순
});
```

### 검색

```cpp
// find: 값 찾기
auto it = find(v.begin(), v.end(), 8);
if (it != v.end()) {
    cout << "찾았다! 위치: " << (it - v.begin()) << endl;
}

// count: 개수 세기
int cnt = count(v.begin(), v.end(), 5);

// binary_search: 이진 검색 (정렬된 상태에서)
bool found = binary_search(v.begin(), v.end(), 8);
```

### 변환/처리

```cpp
// for_each: 각 요소에 함수 적용
for_each(v.begin(), v.end(), [](int& x) { x *= 2; });

// transform: 변환 결과를 저장
vector<int> result(v.size());
transform(v.begin(), v.end(), result.begin(), [](int x) {
    return x * x;
});

// accumulate: 누적 합
#include <numeric>
int sum = accumulate(v.begin(), v.end(), 0);

// min/max_element
auto minIt = min_element(v.begin(), v.end());
auto maxIt = max_element(v.begin(), v.end());
```

### 기타 유용한 알고리즘

```cpp
// reverse: 뒤집기
reverse(v.begin(), v.end());

// unique: 연속 중복 제거 (정렬 후 사용)
sort(v.begin(), v.end());
v.erase(unique(v.begin(), v.end()), v.end());

// remove_if: 조건에 맞는 요소 제거
v.erase(remove_if(v.begin(), v.end(), [](int x) {
    return x < 0;  // 음수 제거
}), v.end());

// any_of, all_of, none_of
bool hasNegative = any_of(v.begin(), v.end(), [](int x) { return x < 0; });
bool allPositive = all_of(v.begin(), v.end(), [](int x) { return x > 0; });
```

---

## 15.6 컨테이너 선택 가이드

```
어떤 컨테이너를 쓸까?

데이터를 순서대로 저장? ─── 예 ──→ 랜덤 접근 필요? ─── 예 ──→ vector
                                        │
                                       아니오
                                        │
                                   앞에도 삽입? ─── 예 ──→ deque
                                        │
                                       아니오
                                        │
                                   중간 삽입 잦음? ── 예 ──→ list

키-값 쌍 저장? ─── 예 ──→ 정렬 필요? ─── 예 ──→ map
                              │
                             아니오 ──→ unordered_map

중복 없는 집합? ── 예 ──→ 정렬 필요? ─── 예 ──→ set
                              │
                             아니오 ──→ unordered_set

LIFO? ──→ stack
FIFO? ──→ queue
```

---

## 핵심 정리

| 개념 | 설명 |
|------|------|
| vector | 동적 배열, 가장 범용적 |
| map | 키-값 쌍, 정렬된 검색 |
| set | 중복 없는 정렬 집합 |
| stack/queue | LIFO/FIFO 자료구조 |
| iterator | 컨테이너 순회를 위한 포인터 같은 객체 |
| sort | 정렬 알고리즘 |
| find | 검색 알고리즘 |
| for_each | 각 요소에 함수 적용 |
| 람다식 | 이름 없는 함수, 알고리즘과 함께 사용 |
