/*
 * scope.c - 변수의 범위(scope) 데모
 *
 * 설명: 지역 변수, 전역 변수, static 변수의 차이를 보여준다.
 * 컴파일: gcc scope.c -o scope
 * 실행: ./scope
 */

#include <stdio.h>

/* === 전역 변수 === */
/* 함수 바깥에서 선언. 모든 함수에서 접근 가능 */
int global_count = 0;   /* 0으로 자동 초기화되지만, 명시적으로 작성 */

/* 함수 선언 */
void demonstrate_local(void);
void demonstrate_static(void);
void increment_global(void);
void block_scope_demo(void);

int main(void)
{
    /* === 1. 지역 변수 === */
    printf("===== 1. 지역 변수 =====\n\n");

    int x = 100;  /* main의 지역 변수 */
    printf("main의 x = %d\n", x);

    demonstrate_local();  /* 함수 안의 지역 변수는 별개 */
    demonstrate_local();  /* 호출할 때마다 새로 생성됨 */

    printf("main의 x (변함없음) = %d\n\n", x);

    /* === 2. static 변수 === */
    printf("===== 2. static 변수 =====\n\n");

    printf("static 변수는 함수 호출 사이에 값이 유지됩니다:\n");
    demonstrate_static();  /* 호출 1 */
    demonstrate_static();  /* 호출 2 */
    demonstrate_static();  /* 호출 3 */
    demonstrate_static();  /* 호출 4 */
    demonstrate_static();  /* 호출 5 */
    printf("\n");

    /* === 3. 전역 변수 === */
    printf("===== 3. 전역 변수 =====\n\n");

    printf("초기 global_count = %d\n", global_count);
    increment_global();  /* 전역 변수 증가 */
    increment_global();
    increment_global();
    printf("main에서 global_count = %d\n", global_count);
    global_count = 0;  /* main에서도 직접 변경 가능 */
    printf("리셋 후 global_count = %d\n\n", global_count);

    /* === 4. 블록 범위 === */
    printf("===== 4. 블록 범위 =====\n\n");
    block_scope_demo();

    /* === 5. 같은 이름의 변수 (섀도잉) === */
    printf("===== 5. 변수 섀도잉 =====\n\n");
    int value = 10;
    printf("바깥 블록: value = %d\n", value);
    {
        int value = 20;  /* 안쪽 블록에서 같은 이름으로 선언 (섀도잉) */
        printf("안쪽 블록: value = %d (바깥 value를 가림)\n", value);
    }
    printf("바깥 블록: value = %d (원래 값 유지)\n\n", value);

    /* === 6. 전역 변수의 위험성 데모 === */
    printf("===== 6. 전역 변수 주의사항 =====\n\n");
    printf("전역 변수는 어디서든 변경 가능하므로 추적이 어렵습니다.\n");
    printf("가능하면 매개변수와 반환값을 사용하여 데이터를 전달하세요.\n");
    printf("\n나쁜 예:\n");
    printf("  int result;  /* 전역 */\n");
    printf("  void calculate() { result = ...; }\n");
    printf("\n좋은 예:\n");
    printf("  int calculate() { return ...; }\n");
    printf("  int result = calculate();\n");

    return 0;
}

/*
 * demonstrate_local - 지역 변수의 특성을 보여준다
 * 호출할 때마다 지역 변수가 새로 생성되고 초기화된다.
 */
void demonstrate_local(void)
{
    int local_var = 0;  /* 매 호출마다 0으로 초기화 */
    local_var++;
    printf("  demonstrate_local: local_var = %d (항상 1)\n", local_var);
    /* 함수가 끝나면 local_var은 소멸한다 */
}

/*
 * demonstrate_static - static 변수의 특성을 보여준다
 * static 변수는 최초 1회만 초기화되고, 이후 값이 유지된다.
 */
void demonstrate_static(void)
{
    static int call_count = 0;  /* 최초 1회만 0으로 초기화 */
    int normal_var = 0;         /* 매번 0으로 초기화 (비교용) */

    call_count++;
    normal_var++;

    printf("  호출 %d회째: static call_count = %d, "
           "normal_var = %d (항상 1)\n",
           call_count, call_count, normal_var);
}

/*
 * increment_global - 전역 변수 global_count를 1 증가시킨다
 */
void increment_global(void)
{
    global_count++;
    printf("  increment_global: global_count = %d\n", global_count);
}

/*
 * block_scope_demo - 블록 범위를 보여준다
 * for 루프, if 문 등의 블록 안에서 선언한 변수는 블록 밖에서 사용 불가.
 */
void block_scope_demo(void)
{
    int outer = 100;
    printf("outer = %d\n", outer);

    /* for 루프의 블록 범위 */
    for (int i = 0; i < 3; i++) {
        int inner = i * 10;  /* for 블록 안의 지역 변수 */
        printf("  i = %d, inner = %d\n", i, inner);
    }
    /* 여기서 i나 inner를 사용하면 컴파일 오류 */

    /* if 블록의 범위 */
    if (outer > 50) {
        int temp = outer * 2;  /* if 블록 안의 지역 변수 */
        printf("  if 블록 안: temp = %d\n", temp);
    }
    /* 여기서 temp를 사용하면 컴파일 오류 */

    printf("\n");
}
