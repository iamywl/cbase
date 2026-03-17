# 제8장: 문자열

## 8.1 C 스타일 문자열 vs std::string

### C 스타일 문자열 (복습)

```cpp
char str1[] = "Hello";           // 문자 배열
char str2[20] = "World";         // 크기 지정
const char* str3 = "Pointer";   // 문자열 포인터
```

C 스타일 문자열의 단점:
- 길이 관리를 수동으로 해야 함 (`strlen`)
- 버퍼 오버플로우 위험 (`strcpy`, `strcat`)
- 비교에 `strcmp` 사용 필요 (`==` 사용 불가)
- 크기 변경 불가

### std::string (C++ 문자열)

`<string>` 헤더에 정의된 **문자열 클래스**이다. 안전하고 편리하다.

```cpp
#include <string>

string s1 = "Hello";
string s2("World");
string s3;  // 빈 문자열
```

---

## 8.2 std::string 기본 연산

### 문자열 결합

```cpp
string first = "Hello";
string second = " World";

string combined = first + second;   // "Hello World"
first += "!";                        // "Hello!"
```

### 문자열 비교

```cpp
string a = "apple";
string b = "banana";

if (a == b) cout << "같다" << endl;
if (a != b) cout << "다르다" << endl;
if (a < b)  cout << "a가 사전순으로 앞" << endl;  // 사전순 비교
```

### 문자열 길이

```cpp
string text = "안녕하세요";

cout << text.length() << endl;  // 바이트 수 (UTF-8에서는 문자 수와 다를 수 있음)
cout << text.size() << endl;    // length()와 동일
cout << text.empty() << endl;   // 비어있으면 true
```

---

## 8.3 주요 멤버 함수

### 접근

| 함수 | 설명 |
|------|------|
| `s[i]` | i번째 문자 접근 (범위 검사 없음) |
| `s.at(i)` | i번째 문자 접근 (범위 검사 있음) |
| `s.front()` | 첫 번째 문자 |
| `s.back()` | 마지막 문자 |

### 수정

| 함수 | 설명 |
|------|------|
| `s.append(str)` | 뒤에 문자열 추가 (`+=`와 동일) |
| `s.insert(pos, str)` | pos 위치에 문자열 삽입 |
| `s.erase(pos, len)` | pos부터 len개 문자 삭제 |
| `s.replace(pos, len, str)` | pos부터 len개를 str로 교체 |
| `s.clear()` | 문자열 비우기 |

### 검색

| 함수 | 설명 |
|------|------|
| `s.find(str)` | str의 첫 위치 반환 (없으면 `string::npos`) |
| `s.rfind(str)` | str의 마지막 위치 반환 |
| `s.find_first_of(chars)` | chars 중 하나가 처음 나타나는 위치 |

### 부분 문자열

```cpp
string text = "Hello, World!";
string sub = text.substr(7, 5);   // "World" (7번 위치부터 5글자)
```

### 변환

```cpp
// 숫자 → 문자열
string numStr = to_string(42);       // "42"
string piStr = to_string(3.14);      // "3.140000"

// 문자열 → 숫자
int num = stoi("42");           // 42
double pi = stod("3.14");      // 3.14
long big = stol("1234567890");  // 1234567890
```

---

## 8.4 문자열 입력

```cpp
string name;

// cin >> : 공백 전까지만 읽음
cin >> name;

// getline : 한 줄 전체 읽음
getline(cin, name);

// cin과 getline을 함께 사용할 때
int age;
cin >> age;
cin.ignore();           // 버퍼에 남은 '\n' 제거
getline(cin, name);     // 이후 getline 사용 가능
```

---

## 8.5 문자열과 범위 기반 for

```cpp
string text = "Hello";

// 문자 하나씩 순회
for (char c : text) {
    cout << c << " ";  // H e l l o
}

// 참조로 문자 수정
for (char& c : text) {
    c = toupper(c);    // 대문자로 변환
}
cout << text << endl;  // "HELLO"
```

---

## 8.6 C 문자열과의 변환

```cpp
string cppStr = "Hello";

// string → C 문자열
const char* cStr = cppStr.c_str();

// C 문자열 → string
const char* original = "World";
string newStr(original);
// 또는
string newStr2 = original;
```
