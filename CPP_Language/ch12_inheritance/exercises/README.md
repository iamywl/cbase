# Chapter 12 연습문제: 상속

## 문제 1: 도형 클래스 계층 (기초)

`Shape` 기본 클래스를 만들고, `Circle`, `Rectangle`, `Triangle` 파생 클래스를 구현하도록 한다.

**요구사항:**
- `Shape`: 색상(`color`), `getArea()`, `getPerimeter()`, `printInfo()`
- `Circle`: 반지름, 넓이 = pi*r^2, 둘레 = 2*pi*r
- `Rectangle`: 가로, 세로, 넓이 = w*h, 둘레 = 2*(w+h)
- `Triangle`: 밑변, 높이, 세 변의 길이, 넓이 = 0.5*b*h

```cpp
Circle c("빨강", 5.0);
Rectangle r("파랑", 4.0, 6.0);
c.printInfo();  // [원] 색상: 빨강, 반지름: 5, 넓이: 78.54, 둘레: 31.42
r.printInfo();  // [사각형] 색상: 파랑, 가로: 4, 세로: 6, 넓이: 24, 둘레: 20
```

---

## 문제 2: 직원 관리 시스템 (중급)

회사 직원 클래스 계층을 설계하도록 한다.

**클래스 구조:**
```
Employee (기본)
├── Manager (관리자) - 보너스 비율
├── Engineer (엔지니어) - 기술 분야, 자격증 수
└── Intern (인턴) - 학교명, 인턴 기간
```

**요구사항:**
- `Employee`: 이름, 사번, 기본급, `calculatePay()`, `printInfo()`
- `Manager`: 기본급 + 보너스(기본급의 n%)
- `Engineer`: 기본급 + 자격증 수당(자격증당 10만원)
- `Intern`: 기본급의 70%
- 각 클래스에서 `calculatePay()`와 `printInfo()`를 재정의

---

## 문제 3: 게임 캐릭터 (중급)

RPG 게임 캐릭터 클래스 계층을 만들도록 한다.

**클래스 구조:**
```
Character (기본)
├── Warrior (전사) - 방어력 보너스
├── Mage (마법사) - 마나, 마법 공격
└── Archer (궁수) - 명중률, 치명타
```

**요구사항:**
- `Character`: 이름, HP, 공격력, `attack()`, `takeDamage()`, `isAlive()`
- `Warrior`: 방어력이 높아 받는 데미지 30% 감소
- `Mage`: 마나를 소비하여 강력한 마법 공격 (`fireball()`)
- `Archer`: 일정 확률로 치명타 (2배 데미지)
- 간단한 전투 시뮬레이션 구현

```cpp
Warrior w("아서", 150, 20, 15);
Mage m("멀린", 80, 10, 100);  // 마나 100

w.attack(m);       // 아서가 멀린에게 20 데미지!
m.fireball(w);     // 멀린의 파이어볼! 50 데미지! (방어로 35만 받음)
```

---

## 문제 4: 교통수단 계층 (기초)

교통수단 클래스 계층을 설계하도록 한다.

**클래스 구조:**
```
Vehicle (기본)
├── Car (자동차) - 문 수, 트렁크 크기
├── Motorcycle (오토바이) - 배기량
└── Bicycle (자전거) - 기어 수
```

**요구사항:**
- `Vehicle`: 브랜드, 속도, `accelerate()`, `brake()`, `printInfo()`
- 각 교통수단마다 최대 속도가 다름 (Car: 200, Motorcycle: 180, Bicycle: 40)
- 각 교통수단마다 가속 방식이 다름
- 연료 시스템: Car와 Motorcycle은 연료 소비, Bicycle은 체력 소비

---

## 문제 5: 다단계 상속 - 대학 구성원 (고급)

대학 구성원 클래스를 3단계 이상으로 설계하도록 한다.

**클래스 구조:**
```
Person (사람)
├── Student (학생)
│   ├── Undergraduate (학부생) - 학년
│   └── Graduate (대학원생) - 연구 주제, 지도교수
├── Staff (직원)
│   ├── Professor (교수) - 연구실, 과목
│   └── Admin (행정직원) - 부서
```

**요구사항:**
- `Person`: 이름, 나이, `introduce()`
- `Student`: 학번, 학과, 학점, `study()`
- `Undergraduate`: 학년(1-4), `attend_class()`
- `Graduate`: 연구 주제, `research()`
- `Professor`: 담당 과목 목록, `teach()`
- 각 클래스에서 `introduce()`를 재정의하여 적절한 자기소개 출력

```cpp
Undergraduate u("김철수", 20, "20230001", "컴퓨터공학", 2);
u.introduce();
// 안녕하세요, 컴퓨터공학과 2학년 김철수입니다. (학번: 20230001)
```

---

## 난이도 가이드

| 문제 | 난이도 | 핵심 개념 |
|------|--------|----------|
| 1번 | ★☆☆ | 기본 상속, 함수 재정의 |
| 2번 | ★★☆ | 상속 계층, 급여 계산 |
| 3번 | ★★☆ | 상속, 게임 로직 |
| 4번 | ★☆☆ | 상속, 멤버 재정의 |
| 5번 | ★★★ | 다단계 상속, 복잡한 계층 구조 |
