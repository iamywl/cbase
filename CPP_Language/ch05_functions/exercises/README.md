# 제5장 연습문제

## 문제 1: 함수 오버로딩 - 타입별 출력
`printType`이라는 함수를 오버로딩하여 다음 타입별로 다른 형식으로 출력하시오.
- `int`: `"[정수] 42"`
- `double`: `"[실수] 3.140000"` (소수점 6자리)
- `char`: `"[문자] A (ASCII: 65)"`
- `bool`: `"[논리] 참"` 또는 `"[논리] 거짓"`
- `string`: `"[문자열] Hello (길이: 5)"`

---

## 문제 2: 기본 매개변수 - 사각형 출력
`drawRectangle(int width, int height, char ch = '*')` 함수를 작성하시오.
- `width`와 `height`로 지정된 크기의 사각형을 `ch` 문자로 출력
- `ch`의 기본값은 `'*'`

**출력 예시:**
```
drawRectangle(5, 3):
*****
*****
*****

drawRectangle(4, 2, '#'):
####
####
```

---

## 문제 3: 참조에 의한 전달 - 정렬
세 개의 정수를 참조로 받아 오름차순으로 정렬하는 함수 `sortThree(int& a, int& b, int& c)`를 작성하시오.

**출력 예시:**
```
세 정수를 입력하세요: 30 10 20
정렬 전: 30 10 20
정렬 후: 10 20 30
```

---

## 문제 4: inline 함수
다음 기능을 하는 `inline` 함수들을 작성하고 활용하시오.
- `inline bool isEven(int n)`: 짝수 여부 반환
- `inline int maxOf(int a, int b)`: 두 수 중 큰 값 반환
- `inline double celsiusToFahrenheit(double c)`: 섭씨를 화씨로 변환

사용자로부터 정수 하나를 입력받아 세 함수를 모두 사용하여 결과를 출력하시오.

---

## 문제 5: 종합 - 간단한 계산기
`calculate`라는 함수를 오버로딩하여 간단한 계산기를 만드시오.

- `double calculate(double a, double b, char op)`: 사칙연산 수행
- `double calculate(double x)`: 제곱 계산 (기본 매개변수 활용도 가능)
- `void calculate(double a, double b, double& sum, double& diff)`: 합과 차를 동시에 참조로 반환

메뉴를 출력하고 사용자 선택에 따라 적절한 함수를 호출하시오.

**출력 예시:**
```
===== 계산기 =====
1. 사칙연산
2. 제곱 계산
3. 합과 차 동시 계산
0. 종료
선택: 1
두 수와 연산자를 입력하세요: 10 3 +
결과: 13
```
