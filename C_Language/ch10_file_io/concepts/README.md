# 제10장: 파일 입출력 (File I/O)

## 10.1 파일 입출력 개념

지금까지는 키보드(stdin)로 입력받고 화면(stdout)에 출력했다. 파일 입출력을 사용하면 **데이터를 파일에 저장하고 읽을 수 있다.**

### 파일 입출력의 흐름

```
1. 파일 열기 (fopen)
        ↓
2. 파일 읽기/쓰기 (fprintf, fscanf, fread, fwrite 등)
        ↓
3. 파일 닫기 (fclose)
```

### FILE 포인터

C에서 파일을 다루려면 `FILE *` 포인터를 사용한다.

```c
FILE *fp;  /* 파일 포인터 선언 */
```

---

## 10.2 fopen, fclose

### fopen - 파일 열기

```c
FILE *fopen(const char *filename, const char *mode);
```

**파일 열기 모드:**

| 모드 | 설명 | 파일 없을 때 |
|------|------|-------------|
| `"r"` | 읽기 전용 | 오류 (NULL 반환) |
| `"w"` | 쓰기 전용 (기존 내용 삭제) | 새로 생성 |
| `"a"` | 추가 쓰기 (기존 내용 유지, 끝에 추가) | 새로 생성 |
| `"r+"` | 읽기/쓰기 | 오류 (NULL 반환) |
| `"w+"` | 읽기/쓰기 (기존 내용 삭제) | 새로 생성 |
| `"a+"` | 읽기/추가 쓰기 | 새로 생성 |
| `"rb"` | 바이너리 읽기 | 오류 |
| `"wb"` | 바이너리 쓰기 | 새로 생성 |

### 사용 예

```c
FILE *fp = fopen("data.txt", "r");

/* 파일 열기 실패 검사 (매우 중요!) */
if (fp == NULL) {
    printf("파일을 열 수 없습니다.\n");
    return 1;
}

/* ... 파일 작업 ... */

fclose(fp);  /* 파일 닫기 (반드시 해야 함!) */
```

### fclose - 파일 닫기

```c
int fclose(FILE *fp);
```

- 파일을 닫지 않으면 **데이터 손실**이 발생할 수 있다.
- 버퍼에 남아 있는 데이터가 파일에 기록되지 않을 수 있다.
- 열 수 있는 파일 수에는 제한이 있으므로 사용 후 반드시 닫아야 한다.

---

## 10.3 텍스트 파일 입출력 함수

### fprintf - 파일에 서식 출력

```c
fprintf(fp, "이름: %s, 나이: %d\n", name, age);
/* printf와 동일하지만, 첫 번째 인자가 파일 포인터 */
```

### fscanf - 파일에서 서식 입력

```c
fscanf(fp, "%s %d", name, &age);
/* scanf와 동일하지만, 첫 번째 인자가 파일 포인터 */
/* 반환값: 성공적으로 읽은 항목 수, 파일 끝이면 EOF */
```

### fgets - 파일에서 한 줄 읽기

```c
char line[256];
fgets(line, sizeof(line), fp);
/* 한 줄을 읽어 line에 저장 (줄바꿈 문자 포함) */
/* 파일 끝에 도달하면 NULL 반환 */
```

### fputs - 파일에 문자열 쓰기

```c
fputs("Hello, File!\n", fp);
/* puts와 달리 자동 줄바꿈이 없으므로 \n을 직접 넣어야 한다 */
```

### fgetc / fputc - 한 문자 읽기/쓰기

```c
int ch = fgetc(fp);    /* 한 문자 읽기 (EOF 확인 가능) */
fputc('A', fp);        /* 한 문자 쓰기 */
```

---

## 10.4 바이너리 파일 입출력

### fread - 바이너리 읽기

```c
size_t fread(void *ptr, size_t size, size_t count, FILE *fp);
```

- `ptr`: 읽은 데이터를 저장할 메모리 주소
- `size`: 각 항목의 바이트 크기
- `count`: 읽을 항목 수
- 반환값: 실제로 읽은 항목 수

```c
int arr[10];
fread(arr, sizeof(int), 10, fp);  /* int 10개를 파일에서 읽기 */
```

### fwrite - 바이너리 쓰기

```c
size_t fwrite(const void *ptr, size_t size, size_t count, FILE *fp);
```

```c
int arr[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
fwrite(arr, sizeof(int), 10, fp);  /* int 10개를 파일에 쓰기 */
```

### 구조체를 바이너리로 저장

```c
typedef struct {
    char name[20];
    int age;
} Person;

Person p = {"Kim", 25};

/* 저장 */
FILE *fp = fopen("person.dat", "wb");
fwrite(&p, sizeof(Person), 1, fp);
fclose(fp);

/* 읽기 */
Person loaded;
fp = fopen("person.dat", "rb");
fread(&loaded, sizeof(Person), 1, fp);
fclose(fp);
```

---

## 10.5 텍스트 모드 vs 바이너리 모드

| 구분 | 텍스트 모드 (`"r"`, `"w"`) | 바이너리 모드 (`"rb"`, `"wb"`) |
|------|---------------------------|-------------------------------|
| 줄바꿈 처리 | OS에 따라 변환 (Windows: `\r\n` <-> `\n`) | 변환 없이 그대로 |
| 용도 | 사람이 읽을 수 있는 텍스트 | 이미지, 구조체 등 이진 데이터 |
| EOF 처리 | Windows에서 `Ctrl+Z`를 EOF로 인식 | 정확한 바이트 수만큼 읽기 |

> **macOS/Linux에서는** 텍스트 모드와 바이너리 모드의 차이가 거의 없지만,
> 이식성을 위해 바이너리 데이터는 반드시 `"rb"`, `"wb"` 모드를 사용해야 한다.

---

## 10.6 fseek, ftell

### fseek - 파일 위치 이동

```c
int fseek(FILE *fp, long offset, int origin);
```

- `offset`: 이동할 바이트 수
- `origin`: 기준 위치
  - `SEEK_SET` (0): 파일 시작
  - `SEEK_CUR` (1): 현재 위치
  - `SEEK_END` (2): 파일 끝

```c
fseek(fp, 0, SEEK_SET);      /* 파일 시작으로 이동 */
fseek(fp, 100, SEEK_SET);    /* 시작에서 100바이트 위치로 */
fseek(fp, -10, SEEK_CUR);    /* 현재 위치에서 10바이트 뒤로 */
fseek(fp, 0, SEEK_END);      /* 파일 끝으로 이동 */
```

### ftell - 현재 파일 위치 확인

```c
long pos = ftell(fp);  /* 현재 파일 위치 (바이트 단위) */
```

### 파일 크기 구하기

```c
fseek(fp, 0, SEEK_END);     /* 파일 끝으로 이동 */
long fileSize = ftell(fp);   /* 현재 위치 = 파일 크기 */
fseek(fp, 0, SEEK_SET);     /* 다시 시작으로 돌아가기 */
printf("파일 크기: %ld 바이트\n", fileSize);
```

### rewind - 파일 시작으로 되돌리기

```c
rewind(fp);  /* fseek(fp, 0, SEEK_SET) 과 동일 */
```

---

## 핵심 요약

| 함수 | 기능 |
|------|------|
| `fopen` | 파일 열기 |
| `fclose` | 파일 닫기 |
| `fprintf` / `fscanf` | 서식 지정 쓰기/읽기 |
| `fgets` / `fputs` | 줄 단위 읽기/쓰기 |
| `fgetc` / `fputc` | 문자 단위 읽기/쓰기 |
| `fread` / `fwrite` | 바이너리 읽기/쓰기 |
| `fseek` / `ftell` | 파일 위치 이동/확인 |
| `rewind` | 파일 시작으로 되돌리기 |

### 파일 입출력 체크리스트

1. `fopen` 후 반드시 **NULL 검사**
2. 작업 완료 후 반드시 **`fclose`**
3. 바이너리 데이터는 **`"rb"`, `"wb"` 모드** 사용
4. `fgets` 사용 시 **줄바꿈 문자** 주의
5. `fscanf` 반환값으로 **EOF** 확인
