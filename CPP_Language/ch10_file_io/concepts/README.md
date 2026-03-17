# 제10장: 파일 입출력

## 10.1 C++ 파일 입출력 개요

C++에서는 `<fstream>` 헤더를 사용하여 파일 입출력을 수행한다.

| 클래스 | 설명 |
|--------|------|
| `ifstream` | 파일 입력 (읽기) |
| `ofstream` | 파일 출력 (쓰기) |
| `fstream` | 파일 입출력 (읽기 + 쓰기) |

C에서 `fopen/fclose/fprintf/fscanf`를 사용했다면, C++에서는 **스트림 객체**를 사용한다.

---

## 10.2 파일 쓰기 (ofstream)

```cpp
#include <fstream>
#include <string>

ofstream outFile("output.txt");  // 파일 열기 (없으면 생성)

if (outFile.is_open()) {
    outFile << "안녕하세요!" << endl;
    outFile << "C++ 파일 입출력 예제입니다." << endl;
    outFile << "숫자: " << 42 << endl;
    outFile.close();  // 파일 닫기
} else {
    cout << "파일을 열 수 없습니다." << endl;
}
```

### 파일 열기 모드

```cpp
// 기본: 덮어쓰기
ofstream out1("file.txt");

// 추가 모드 (append)
ofstream out2("file.txt", ios::app);

// 이진 모드
ofstream out3("file.bin", ios::binary);

// 여러 모드 조합
ofstream out4("file.txt", ios::out | ios::app);
```

| 모드 | 설명 |
|------|------|
| `ios::out` | 쓰기 모드 (기본) |
| `ios::app` | 추가 모드 (파일 끝에 쓰기) |
| `ios::trunc` | 파일 내용 삭제 후 쓰기 |
| `ios::in` | 읽기 모드 |
| `ios::binary` | 이진 모드 |

---

## 10.3 파일 읽기 (ifstream)

### 단어 단위 읽기

```cpp
ifstream inFile("input.txt");

if (inFile.is_open()) {
    string word;
    while (inFile >> word) {  // 공백 기준으로 단어 읽기
        cout << word << endl;
    }
    inFile.close();
}
```

### 줄 단위 읽기

```cpp
ifstream inFile("input.txt");

if (inFile.is_open()) {
    string line;
    while (getline(inFile, line)) {  // 한 줄씩 읽기
        cout << line << endl;
    }
    inFile.close();
}
```

### 형식화된 데이터 읽기

```cpp
// data.txt 내용:
// 홍길동 95
// 김철수 87
// 이영희 92

ifstream inFile("data.txt");
string name;
int score;

while (inFile >> name >> score) {
    cout << name << ": " << score << "점" << endl;
}
inFile.close();
```

---

## 10.4 fstream (읽기 + 쓰기)

```cpp
fstream file("data.txt", ios::in | ios::out);

if (file.is_open()) {
    // 읽기
    string line;
    while (getline(file, line)) {
        cout << line << endl;
    }

    // 쓰기 위치를 파일 끝으로 이동
    file.clear();                    // EOF 플래그 초기화
    file.seekp(0, ios::end);        // 파일 끝으로 이동
    file << "새로운 줄 추가" << endl;

    file.close();
}
```

---

## 10.5 파일 입출력 주의사항

### 파일 열기 확인

```cpp
ifstream file("data.txt");
if (!file.is_open()) {
    cerr << "오류: 파일을 열 수 없습니다." << endl;
    return 1;
}
```

### 자동 닫기 (RAII)

C++의 파일 스트림 객체는 **소멸자에서 자동으로 파일을 닫는다**.
따라서 블록 범위를 벗어나면 자동으로 닫히지만, 명시적으로 `close()`를 호출하는 것이 좋은 습관이다.

```cpp
{
    ofstream file("output.txt");
    file << "데이터" << endl;
    // 블록 끝에서 자동으로 file.close() 호출
}
```

### 에러 처리

```cpp
ifstream file("data.txt");

if (file.fail()) {
    cerr << "파일 열기 실패" << endl;
}

// 읽기 중 에러 확인
if (file.bad()) {
    cerr << "심각한 I/O 에러" << endl;
}

// EOF 확인
if (file.eof()) {
    cout << "파일 끝에 도달" << endl;
}
```

---

## 10.6 C 파일 입출력과의 비교

| 기능 | C (`<cstdio>`) | C++ (`<fstream>`) |
|------|---------------|-------------------|
| 파일 열기 | `fopen()` | 생성자 또는 `open()` |
| 파일 닫기 | `fclose()` | `close()` 또는 소멸자 |
| 쓰기 | `fprintf()` | `<<` 연산자 |
| 읽기 | `fscanf()` | `>>` 연산자, `getline()` |
| 에러 확인 | `ferror()` | `fail()`, `bad()` |
| 타입 안전성 | 낮음 | 높음 |
| 객체지향 | 아님 | 스트림 객체 |
