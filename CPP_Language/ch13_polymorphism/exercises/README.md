# Chapter 13 연습문제: 다형성

## 문제 1: 동물원 시뮬레이터 (기초)

`Animal` 추상 클래스를 기반으로 동물원을 시뮬레이션하도록 한다.

**요구사항:**
- `Animal` (추상): `speak()`, `move()`, `eat()` 순수 가상 함수
- `Lion`: "으르렁!", 걷기, 고기 먹기
- `Eagle`: "끼에에!", 날기, 물고기 먹기
- `Penguin`: "펭!", 뒤뚱걷기, 물고기 먹기
- `Snake`: "쉬이...", 기어가기, 쥐 먹기

동물원(`Zoo`) 클래스:
- `vector<unique_ptr<Animal>>` 으로 동물 관리
- `addAnimal()`: 동물 추가
- `dailyRoutine()`: 모든 동물의 하루 일과 출력
- `rollCall()`: 동물 이름 호출하면 각자 대답

```cpp
Zoo zoo;
zoo.addAnimal(make_unique<Lion>("심바"));
zoo.addAnimal(make_unique<Eagle>("독수리"));
zoo.dailyRoutine();
// 심바: 으르렁! (걷기) (고기 먹기)
// 독수리: 끼에에! (날기) (물고기 먹기)
```

---

## 문제 2: 결제 시스템 (중급)

다양한 결제 방식을 다형성으로 구현하도록 한다.

**클래스 구조:**
```
Payment (추상)
├── CreditCard - 카드번호, 할부 개월수
├── BankTransfer - 계좌번호, 은행명
├── MobilePayment - 전화번호, 앱 이름
└── Cash - 현금
```

**순수 가상 함수:**
- `processPayment(int amount)`: 결제 처리
- `refund(int amount)`: 환불 처리
- `getPaymentInfo()`: 결제 정보 문자열

**추가 요구사항:**
- 각 결제 방식마다 수수료가 다름 (카드 2.5%, 계좌 1%, 모바일 1.5%, 현금 0%)
- 결제 내역을 저장하고 총액 계산

```cpp
vector<unique_ptr<Payment>> payments;
payments.push_back(make_unique<CreditCard>("1234-5678", 3));
payments.push_back(make_unique<MobilePayment>("010-1234-5678", "카카오페이"));

for (auto& p : payments) {
    p->processPayment(50000);  // 다형성!
}
```

---

## 문제 3: 그래픽 에디터 (중급)

간단한 그래픽 에디터의 도형 시스템을 구현하도록 한다.

**추상 클래스:** `Drawable`
- `virtual void draw() const = 0`
- `virtual void resize(double factor) = 0`
- `virtual void move(double dx, double dy) = 0`
- `virtual double getArea() const = 0`
- `virtual Drawable* clone() const = 0` (복제 패턴)

**구체 클래스:** `Circle`, `Rectangle`, `Line`, `Text`

**Canvas 클래스:**
- 도형 목록 관리 (`vector<unique_ptr<Drawable>>`)
- `drawAll()`: 모든 도형 그리기
- `resizeAll(double factor)`: 모든 도형 크기 변경
- `moveAll(double dx, double dy)`: 모든 도형 이동
- `duplicateAll()`: 모든 도형 복제

---

## 문제 4: 로그 시스템 (고급)

로그 출력 대상을 다형성으로 구현하도록 한다.

**추상 클래스:** `Logger`
- `virtual void log(string level, string message) = 0`
- 레벨: INFO, WARNING, ERROR

**구체 클래스:**
- `ConsoleLogger`: 콘솔에 출력
- `FileLogger`: 파일에 저장 (파일명 지정)
- `FilteredLogger`: 특정 레벨 이상만 출력 (데코레이터 패턴)

**MultiLogger 클래스:**
- 여러 Logger를 동시에 사용
- 한 번의 `log()` 호출로 모든 Logger에 전달

```cpp
MultiLogger logger;
logger.add(make_unique<ConsoleLogger>());
logger.add(make_unique<FileLogger>("app.log"));
logger.add(make_unique<FilteredLogger>(
    make_unique<ConsoleLogger>(), "ERROR"));

logger.log("ERROR", "심각한 오류 발생!");
// → 콘솔에 출력 + 파일에 저장 + 필터링된 콘솔에도 출력
```

---

## 문제 5: 전략 게임 유닛 (중급)

전략 게임의 유닛 시스템을 다형성으로 구현하도록 한다.

**추상 클래스:** `Unit`
- `virtual void attack(Unit& target) = 0`
- `virtual void defend() = 0`
- `virtual void specialAbility() = 0`
- 공통: HP, 공격력, 방어력, `isAlive()`, `takeDamage()`

**유닛 종류:**
- `Soldier`: 근접 공격, 방패 방어, 돌격 (특수)
- `Archer`: 원거리 공격, 후퇴 방어, 화살비 (특수)
- `Healer`: 약한 공격, 회피 방어, 치유 (특수 - 아군 HP 회복)
- `Knight`: 강한 근접, 높은 방어, 돌진 (특수)

**Army 클래스:**
- `vector<unique_ptr<Unit>>`으로 부대 관리
- `allAttack(Unit& target)`: 전체 공격
- `showStatus()`: 전체 상태 표시
- `removeDeadUnits()`: 사망한 유닛 제거

전투 시뮬레이션: 두 부대가 서로 공격하여 승패 결정

---

## 난이도 가이드

| 문제 | 난이도 | 핵심 개념 |
|------|--------|----------|
| 1번 | ★☆☆ | 순수 가상 함수, unique_ptr |
| 2번 | ★★☆ | 추상 클래스, 인터페이스 설계 |
| 3번 | ★★☆ | 다형성, clone 패턴 |
| 4번 | ★★★ | 데코레이터 패턴, 다중 출력 |
| 5번 | ★★☆ | 다형성, 게임 로직 |
