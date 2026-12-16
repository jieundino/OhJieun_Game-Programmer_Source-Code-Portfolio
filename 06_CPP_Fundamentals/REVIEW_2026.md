# 2026.12 코드 재검토 및 개선

2021년 2학기 C++ 전공 과제 19개는 기존 공개용 정리 상태로 보존합니다. 아래 두 개선본은 2026.12.16 지원자가 요청한 개선 방향을 바탕으로 ChatGPT가 코드 작성 및 컴파일·실행 검증을 수행한 별도 학습 예제입니다. 개선 코드 작성에는 AI를 활용했으며, 이후 지원자가 OnlineGDB에서 직접 재실행했습니다.

| 실습 | 원본의 범위 | 2026 개선 |
| --- | --- | --- |
| Lab 05-1 | 복사 생성자와 소멸자, 깊은 복사 | 복사 대입 연산자 추가, Rule of Three 충족, 자기 대입·연쇄 대입 검증 |
| Lab 14-1 | 기반 포인터로 draw() 호출, 객체 해제 누락 | 가상 소멸자, override, unique_ptr 기반 RAII, reset()을 통한 다형적 소멸 검증 |

## Lab 05-1 — 소유 객체의 복사

- [원본](./Lab_05_1/main.cpp) · [원본 오류 분석](./Lab_05_1/DEBUGGING.md) · [개선본](./Lab_05_1/review_2026/improved.cpp)
- 모든 생성 경로에서 각 객체는 유효한 int 할당 영역 하나를 소유합니다. 복사 대입은 목적 객체의 기존 할당 영역에 값을 복사하므로 불필요한 재할당 없이 독립된 소유권을 유지합니다. 자기 대입은 명시적으로 제외하고 *this를 반환합니다.
- 학습 목적으로 raw pointer 소유를 유지했습니다. 실제로 int 하나만 저장한다면 값 멤버를 사용해 Rule of Zero를 적용하는 편이 단순합니다.

## Lab 14-1 — 다형적 객체 수명

- [원본](./Lab_14_1/main.cpp) · [개선본](./Lab_14_1/review_2026/improved.cpp)
- 기반 클래스에 가상 소멸자를 추가해 기반 타입을 통해 삭제할 때 파생 소멸자가 호출되도록 합니다. unique_ptr<GameCharacter>와 make_unique를 사용하여 소유권을 표현하고, reset()으로 명시적으로 해제하여 소멸 시점을 검사합니다. 스코프 종료 또는 예외 시에도 소유 객체가 정리되는 구조입니다.
- 세 파생 클래스의 draw() 및 소멸 호출 횟수, 기반 클래스 소멸 횟수, 해제 후 빈 소유 포인터를 assert로 확인합니다. 콘솔 예제이며 실제 그래픽스/전투 기능 구현은 아닙니다.

## 실행 검증 기록 (ChatGPT 실행 환경, Linux, 2026.12.16)

두 개선본을 각각 g++로 C++17, -Wall -Wextra -Wpedantic -Werror 옵션을 사용해 컴파일·실행했습니다. Clang 17.0.0에서 동일 경고 옵션과 AddressSanitizer/UndefinedBehaviorSanitizer 및 누수 검사를 적용해 다시 실행했습니다. 두 실행 방식 모두 종료 코드 0, 아래 출력 확인, sanitizer 진단 없음입니다. 원본 19개 전체는 이번에 재실행하지 않았습니다.

```bash
# 각 개선본 폴더에서 독립 실행 (NDEBUG를 정의하지 않음)
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror improved.cpp -o improved
./improved
clang++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -g \
  -fsanitize=address,undefined -fno-omit-frame-pointer improved.cpp -o improved_san
ASAN_OPTIONS=detect_leaks=1 ./improved_san
```

Lab 05 출력 (4개 검증):
```text
PASS: copy construction (20, 10)
PASS: copy assignment and independent values
PASS: self-assignment
PASS: chained assignment
```

Lab 14 출력 (2개 검증):
```text
Hobbit
Titan
Magician
PASS: virtual dispatch (3 derived classes)
PASS: derived and base destruction (3 each)
```

위 sanitizer 검증은 ChatGPT 환경에서 실행한 두 콘솔 예제의 경로에 한정되며, 전체 코드의 안전성을 보증하지 않습니다.

## 지원자 직접 실행 확인 (2026.12.16)

AI 보조 개선본을 [OnlineGDB C++ 컴파일러](https://www.onlinegdb.com/online_c++_compiler#)에서 직접 실행해 확인했습니다. 지원자 본인의 실행 확인을 바탕으로 기록하며, OnlineGDB의 컴파일러 버전·옵션·출력 로그는 별도로 확보하지 않았습니다. 위 GCC/Clang 및 sanitizer 검증 결과와는 구분합니다. 개선 코드 자체는 변경하지 않았습니다.
