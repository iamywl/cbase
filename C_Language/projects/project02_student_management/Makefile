# ============================================
#  Makefile - 학생 성적 관리 시스템 빌드 파일
# ============================================
#
#  Makefile이란?
#   - 프로그램 빌드(컴파일)를 자동화하는 파일입니다.
#   - 'make' 명령어 하나로 여러 파일을 한번에 컴파일할 수 있습니다.
#
#  사용법:
#   make          → 프로그램 빌드
#   make clean    → 빌드 파일 삭제
#   make run      → 빌드 후 실행

# 컴파일러 설정
CC = gcc
CFLAGS = -Wall -g

# 실행 파일 이름
TARGET = student_mgr

# 소스 파일 목록
SRCS = main.c student.c

# 오브젝트 파일 목록 (.c → .o 로 변환)
OBJS = $(SRCS:.c=.o)

# 기본 목표: 실행 파일 생성
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)
	@echo "[빌드 완료] ./$(TARGET) 로 실행하세요."

# .c 파일을 .o 파일로 컴파일하는 규칙
%.o: %.c student.h
	$(CC) $(CFLAGS) -c $< -o $@

# 빌드 후 바로 실행
run: $(TARGET)
	./$(TARGET)

# 빌드 파일 삭제
clean:
	rm -f $(OBJS) $(TARGET) $(DATA_FILE)
	@echo "[정리 완료] 빌드 파일이 삭제되었습니다."

# phony 타겟: 파일 이름과 겹치지 않도록 선언
.PHONY: clean run
