# 오지은 | Game Client Programmer

**C# · 객체지향 프로그래밍 · 자료구조 · 데이터 기반 시스템 · 런타임 안정성**

Unity/C# 팀 게임 두 편의 출시를 경험했습니다. 네 발자국에서는 메인 클라이언트 프로그래머로 CSV 기반 대사·이벤트, 저장·복원, 연구 로그 수집을 담당했습니다. 필연과 우연에서는 퍼즐 입력, 행동력·날짜 전환, 효과음 채널을 구현했습니다. 반복 입력이나 저장 실패처럼 정상적인 플레이 경로에서 벗어나는 문제를 재현하고 수정해 왔습니다.

[Notion 포트폴리오](https://rich-ulna-bb7.notion.site/Game-Client-Programmer-Portfolio-cebdb6505b7c839cb7d381a8c769ed5b) · [프로젝트별 기여 범위](./01_Project_Contribution.md) · [소스코드 인덱스](./02_SourceCode_Index.md)

## 🎮 게임 플레이 · 영상 · 팀 원본 프로젝트

| 게임 | 직접 플레이 / 빌드 접근 | 플레이 영상 | 팀 원본 GitHub |
| --- | --- | --- | --- |
| **네 발자국** · PC 출시 | [STOVE에서 게임 확인·플레이](https://store.onstove.com/ko/games/103726) | [플레이 영상](https://youtu.be/013OU2ZJlbk) | [Team Meowment · FourFootsteps](https://github.com/zen0113/FourFootsteps) |
| **필연과 우연** · PC/iOS 출시 | [STOVE에서 게임 확인·플레이](https://store.onstove.com/ko/games/102828) · [iOS App Store](https://apps.apple.com/kr/app/%ED%95%84%EC%97%B0%EA%B3%BC-%EC%9A%B0%EC%97%B0/id6757942408) | [플레이 영상](https://youtu.be/kjaH9fDRmMo) | [Team Fate · 원본 저장소](https://github.com/ollan365/Fate) |
| **Hey Cheese!** · Android 테스트 빌드 | — | [시연 영상](https://youtu.be/4RVUEoXP8Yw) | [Team EMO · HeyCheese](https://github.com/limce106/HeyCheese) |

## 대표 프로젝트

| 프로젝트 | 역할 및 구현 | 자료 |
| --- | --- | --- |
| **네 발자국** (2025.03–2026.02) | 4인 팀 / 메인 클라이언트. **전체 약 45% · 개발 약 60%**. CSV 이벤트·대사 Queue, Save/Load, 씬 전환 UI 초기화. 별도 연구 브랜치에서 로그 전송·재시도 구현 | [코드](./05_SourceCode/02_FourFootsteps_DataDrivenSystems/) · [STOVE](https://store.onstove.com/games/103726) · [영상](https://youtu.be/013OU2ZJlbk) |
| **필연과 우연** (2024.03–2026.01) | 6인 팀 / 클라이언트·시스템. **전체 약 20% · 개발 약 45%**. 드롭 퍼즐·행동력·날짜, Save/Load 상태 복원, AudioSource 채널, 출시·전시 QA | [코드](./05_SourceCode/01_Fate_RuntimeSystems/) · [STOVE](https://store.onstove.com/ko/games/102828) · [영상](https://youtu.be/kjaH9fDRmMo) |
| **Unity Skill Logic Prototype** (2026.07) | 개인 학습 프로젝트. 강의와 AI 코드 생성·수정 도움으로 스킬 데이터와 실행 상태, 대상 판정, 쿨타임을 구현하고 Unity에서 직접 검증 | [코드](./05_SourceCode/00_UnitySkillLogicPrototype/) · [영상](https://youtu.be/QM03HsZIwEM) |
| **Hey Cheese!** (2025.03–07) | 4인 팀 / 미니게임 클라이언트. **전체 약 20% · 개발 약 25%**. 4종 미니게임과 Android 빌드, TTS 오류 처리·문자열 전처리, 카메라 촬영·감정 분석 실행 순서 수정 | [코드](./05_SourceCode/03_HeyCheese_MinigamePrototypes/) · [영상](https://youtu.be/4RVUEoXP8Yw) |

**기여도:** 전체 프로젝트 비중에는 기획·아트 등 팀 업무를 포함하고, 개발 비중은 클라이언트 개발 파트를 기준으로 합니다. 수치는 역할 분담을 바탕으로 한 추정치입니다. [담당 범위 상세](./01_Project_Contribution.md)

## 팀 게임의 AI 활용

- **네 발자국:** 코딩 작업의 약 40~50%에서 AI 도구를 활용했습니다(개인 회고 기준). 구현 초안과 오류 해결에 활용하고, Unity에서 실행하며 수정·통합했습니다. 일정 내 기능 개발에 시간을 배분하기 위한 보조 수단이었습니다.
- **필연과 우연:** 코딩 작업의 약 20~30%에서 AI 도움을 받았습니다(개인 회고 기준). 날짜 전환 연출 방식, 막히는 로직, 컴파일 오류의 원인 분석 및 수정안을 참고하고 직접 고쳐 적용했습니다.
- **Hey Cheese!:** 코드 작성에는 AI를 사용하지 않았습니다. 시스템 구조와 흐름을 구상하는 단계에서 참고했습니다.

비율은 AI가 작성한 코드 줄 수나 커밋 비중이 아니라, **개발 중 AI 도움을 활용했다고 기억하는 코딩 작업의 대략적인 비중**입니다. [AI 활용 및 실제 검증](./docs/AI_ASSISTED_DEVELOPMENT.md) · [프로젝트 기여 범위](./01_Project_Contribution.md)

## 진행 중인 게임 최적화 — Guilty Escape (2026.12)

2022년 팀 제작 3D 퍼즐 게임을 개인 저장소에서 분석·개선하고 있습니다. Windows Player 계측 후 Smartphone 본체 텍스처 5개의 압축 설정을 조정해 관련 6개 텍스처 Native Size 합계를 <b>107.00 → 27.00 MiB (−74.76%)</b>로 낮췄습니다. Release 배포 크기는 **−6.81%**, 책 미니게임 GC Alloc/frame **p50은 88 → 50 B**였습니다. 단, p99는 260 → 300 B로 증가했고 변경 후 Release는 타이틀만 측정해 전체 게임 FPS·프로세스 메모리 개선은 주장하지 않습니다.

[최적화 기술 노트](./03_Technical_Notes/08_GuiltyEscape_Windows_Optimization.md) · [코드와 측정 기록](https://github.com/jieundino/Unity-3d-game-remake/tree/perf/guilty-escape-optimization) · [변경 커밋](https://github.com/jieundino/Unity-3d-game-remake/commit/2abb5c00e6819328549a32ec29357b2dd22dc25a)

## 기술 및 권장 코드 열람 순서

| 역량 | 실제 적용 사례 | 기술 노트 |
| --- | --- | --- |
| 데이터 기반 시스템 | CSV와 ID로 이벤트 조회, 조건 판정과 결과 실행 분리, Dialogue Queue | [이벤트 시스템](./03_Technical_Notes/03_FourFootsteps_CSV_Event_System.md) |
| 저장·복원 | 복합 타입의 값과 타입 정보 분리, 임시 파일 교체 및 백업, 원본 상태 기반 파생 값 재계산 | [Save/Load](./03_Technical_Notes/04_FourFootsteps_SaveLoad_System.md) |
| 객체지향 및 상태 관리 | ActionPointManager 공통 흐름과 Room별 예외 규칙 분리, 반복 입력 방어 | [행동력 시스템](./03_Technical_Notes/01_Fate_ActionPointManager.md) |
| UI와 입력 | RectTransformUtility 좌표 변환, DropZone 탐색 및 배치 제약, 터치 입력과 진행도 표시 | [퍼즐 코드](./05_SourceCode/01_Fate_RuntimeSystems/PuzzleDragAndDropSystem/) · [미니게임](./03_Technical_Notes/05_HeyCheese_Minigame_Logic.md) |
| 자료구조 및 전투 검증 | ScriptableObject 설정과 슬롯별 상태 분리, HashSet으로 동일 적 중복 피해 방지 | [스킬 검증](./03_Technical_Notes/00_UnitySkillLogicPrototype_Architecture_Verification.md) |
| 런타임 자원 관리 | AudioSource 예약 채널, Round-robin 탐색, Voice Stealing 및 반복 클릭 제어 | [SFX 채널](./03_Technical_Notes/02_Fate_SFX_Priority_Channel.md) |
| 비동기 통신 | 연구용 브랜치의 UnityWebRequest·PlayerPrefs 재전송 대기열 및 회차별 로그 식별 | [로그 코드](./05_SourceCode/02_FourFootsteps_DataDrivenSystems/LogSystem/) · [팀 원본 연구 브랜치](https://github.com/zen0113/FourFootsteps/tree/event-log-tracking) |

[런타임 문제 및 수정 기록](./04_Runtime_Issue_Analysis/Runtime_Issue_Analysis.md)

## 팀 개발에서의 콘텐츠 수정과 오류 대응

- **네 발자국:** 대사 데이터의 SoundID로 효과음을 연결하고 Next에 Event ID를 지정하는 방식을 코드와 함께 팀원에게 설명했습니다. 콘텐츠 데이터와 실행 코드를 분리해 이미 정의된 규칙 안에서는 코드 수정 없이 대사와 이벤트를 연결할 수 있도록 했습니다. [이벤트 기술 노트](./03_Technical_Notes/03_FourFootsteps_CSV_Event_System.md)
- **필연과 우연:** 비대면 회의에서 재현 조건과 수정 범위가 엇갈리는 문제를 줄이기 위해 발생 환경, 재현 단계, 기대·실제 결과, 로그와 추정 원인을 Notion에 정리해 공유했습니다. 수정 후 관련 상태와 UI를 다시 확인했습니다. [런타임 이슈 기록](./04_Runtime_Issue_Analysis/Runtime_Issue_Analysis.md)

## 프로그래밍 기본기 및 전공 학습

**2026.12 C++ 코드 재검토 (AI 보조):** [복사 대입·가상 소멸자 개선 및 검증 기록](./06_CPP_Fundamentals/REVIEW_2026.md). 2021년 원본은 보존했고, 개선 코드는 ChatGPT로 작성·검증한 별도 예제이며, 이후 지원자가 OnlineGDB에서 직접 실행해 확인했습니다.


주력 개발 언어는 C#이며, C++는 대학 전공 수업에서 학습했습니다. [C++ 전공 실습 기록](./06_CPP_Fundamentals/)에 2021년 2학기 2 ~ 7, 9 ~ 12, 14주차의 콘솔 실습 19개를 정리했습니다. 클래스·생성자·소멸자, 헤더/구현 분리, 깊은 복사, 포인터/참조 오버로딩, 객체 합성, 연산자 오버로딩, 상속, 순수 가상 함수와 동적 디스패치를 확인할 수 있습니다. C++ 게임 개발 경험과는 구분합니다.

Unity 프로젝트에서 적용한 기본기: Dictionary 기반 데이터 조회, Queue 기반 실행 순서, HashSet 기반 중복 제거, 추상 클래스와 상속, 직렬화 및 파일 처리, UI 좌표 변환. C++ 실습에서는 포인터의 주소 공유와 복사 생성자, 기반 클래스 포인터를 통한 가상 함수 호출을 다뤘습니다. [깊은 복사 오류 분석](./06_CPP_Fundamentals/Lab_05_1/DEBUGGING.md) · [가상 함수 실습](./06_CPP_Fundamentals/Lab_14_1/main.cpp)

## 개발 도구와 서비스 통합

| 프로젝트 | 담당 작업 | 자료 |
| --- | --- | --- |
| **Unity QA Companion** (2026) | 이슈·테스트 케이스·실행 기록·버그 리포트 관계 및 JSON 검증 규칙 설계. AI 코딩 도구로 웹 구현을 보조받았으며 실제 빌드 판정은 사람이 수행 | [기술 노트](./03_Technical_Notes/06_UnityQACompanion_AI_Workflow.md) · [GitHub](https://github.com/jieundino/Unity-QA-Companion) · [데모](https://unity-qa-companion.vercel.app/) |
| **읽어볼래** (2026.11–12) | SeSAC 6인 팀 / PM·서비스 기획·데이터 정제·통합. **전체 약 30%**. 8,731권 분석, 표준 태그 200개, 도서–태그 연결 19,286행 및 취향 선택지 30개 매핑 정리. Azure VM 디스크 30→64GiB 확장, Docker 이미지 교체와 API 연동 검증 | [기술 노트](./03_Technical_Notes/07_Readable_Service_Integration.md) · [Notion](https://rich-ulna-bb7.notion.site/AI-437db6505b7c811cb9f9c81f604ccd3f) |

읽어볼래의 추천 모델과 웹 서비스는 팀 공동 결과물입니다. 개인 기여는 데이터 정제, 정책 조율, 배포와 통합 검증이며 실시간 게임 서버 개발 경험과는 구분합니다.

## 출시 및 연구

- 네 발자국: STOVE 출시, 후속 연구 2026.04까지 진행. [학술지 제1저자](https://doi.org/10.22819/kscg.2026.39.4.002).
- 필연과 우연: STOVE·App Store 출시, 2025 BIC·Beaver Rocks 전시(팀 성과).
- Hey Cheese!: Android 테스트 빌드, 일반 초등학생 30명 파일럿 테스트. [JCCT 제3저자](https://doi.org/10.17703/JCCT.2025.11.6.321).

[성과 및 참고 자료](./docs/EVIDENCE_AND_SCOPE.md)

## 코드 범위

팀 프로젝트는 개인 담당 소스만 선별 수록했습니다. 독립 실행 빌드는 상단의 스토어 및 영상 링크를 참조할 수 있습니다. 개인 스킬 프로토타입은 AI 생성·수정 코드가 포함되어 있으며 직접 작성 비율은 산정하지 않았습니다. [AI 활용 기록](./docs/AI_ASSISTED_DEVELOPMENT.md)
