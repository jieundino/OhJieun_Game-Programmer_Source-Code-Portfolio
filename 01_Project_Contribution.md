# 프로젝트 기여 범위 및 코드 소유권

개인 및 팀 프로젝트에서 제가 담당한 작업, 공개한 코드의 범위와 AI 활용 범위를 정리했습니다. 팀 프로젝트 기여율은 역할 분담에 따른 개인 추정치이며 코드 줄 수나 작업 시간으로 측정한 수치가 아닙니다.

## 팀 프로젝트별 담당 범위

| 프로젝트 | 팀 / 역할 | 전체 프로젝트 | 개발 파트 | 직접 담당 |
| --- | --- | ---: | ---: | --- |
| [네 발자국](./05_SourceCode/02_FourFootsteps_DataDrivenSystems/) | 4인 · 메인 클라이언트 / 초기 콘셉트 기획 | 약 45% | 약 60% | CSV 대사·이벤트, Save/Load, 연구용 행동 로그, 출시 빌드 점검 |
| [필연과 우연](./05_SourceCode/01_Fate_RuntimeSystems/) | 6인 · 클라이언트·시스템 / QA | 약 20% | 약 45% | 반짇고리 퍼즐, 행동력·날짜, 상호작용, SFX 채널, 출시·전시 QA |
| [Hey Cheese!](./05_SourceCode/03_HeyCheese_MinigamePrototypes/) | 4인 · 미니게임 클라이언트 | 약 20% | 약 25% | 4종 미니게임, TTS 오류 처리, 촬영·감정 분석 호출 순서, Android 점검 |
| [읽어볼래](./03_Technical_Notes/07_Readable_Service_Integration.md) | 6인 · PM / 서비스 기획·데이터·통합 | 약 30% | — | 표준 태그·취향 매핑, 추천 평가 취합, Azure VM·Docker 교체 및 API 검증 |

기여도는 팀 내 역할 분담에 따른 **개인 추정치**입니다. 개발 파트 비율이 별도로 확인되지 않은 읽어볼래에는 기재하지 않았습니다. 팀 원본 저장소와 개인 선별 코드는 구분합니다.

---

## 팀 게임 AI 활용 범위

| 프로젝트 | 코딩 과정에서 AI를 활용한 비중 | 사용 방식 |
| --- | --- | --- |
| 네 발자국 | 약 40~50% | 코드 초안·문제 해결 제안 활용 후 Unity에서 수정·통합·실행 확인 |
| 필연과 우연 | 약 20~30% | 날짜 전환 연출, 구현이 막힌 부분, 컴파일 오류 해결에 참고 후 직접 수정 |
| Hey Cheese! | 코딩에는 미사용 | 시스템 구조·흐름 구상에 참고 |

이 비중은 프로젝트 **기여도**나 AI가 작성한 **코드 줄 수**가 아닙니다. 당시 코딩 과정에서 AI의 도움을 활용한 작업에 대한 개인 추정치입니다. [상세 활용 기록](./docs/AI_ASSISTED_DEVELOPMENT.md)

---

# 1. Unity Skill Logic Prototype

## 1.1 프로젝트 정보

| 항목 | 내용 |
| --- | --- |
| 개발 형태 | 개인 기술 프로토타입 |
| 담당 역할 | Solo Developer / System Designer |
| 담당 기간 | 2026.07 |
| 주요 기술 | Unity, C#, ScriptableObject, Coroutine, Physics Query, UGUI |
| 결과 | Normal·DoT·Area 스킬 실행 구조, 기능 검증 영상 및 기술 문서 작성 |

## 1.2 기여 범위

| 기준 | 실제 내용 | 근거 |
| --- | --- | --- |
| 프로젝트 형태 | **1인 프로젝트** | 목표 설정과 학습·개발 과정 진행, 최종 Unity QA 수행 |
| 코드 구현 | **AI 에이전트의 코드 생성·수정 도움 포함** | 오류·원하는 동작을 설명하고 제안을 받아 적용·수정 |
| 제출 C# 코드의 직접 작성 비율 | **미산정** | AI가 생성한 코드와 직접 수정한 코드가 혼재하며 비율을 측정하지 않음 |
| QA | **AI 목록 작성 보조, 실제 실행 검증 직접 수행** | 정상·실패·경계 조건의 동작을 Unity에서 확인 |
| 문서 | **AI 에이전트 작성·정리 보조** | 기술 설명과 QA 기록 초안 정리에 사용 |

## 1.3 구현 및 검증 기능 (AI 코드 생성 도움 포함)

- 일반적인 전투 스킬 명세를 Data → Runtime State → Validation → Execution → Feedback 단계로 분해
- ScriptableObject 기반 스킬 설정 데이터 구조 설계
- Skill Asset과 슬롯별 Runtime 쿨타임 상태 분리
- 스킬 사용 요청, 실행 가능 상태 확인, 실제 효과 실행 책임 분리
- 가장 가까운 유효 대상 탐색과 사거리 검증
- Normal / DoT / Area 스킬 실행 규칙 구현
- Coroutine 기반 DoT 처리와 재적용 시 Refresh 정책 구현
- `Physics.OverlapSphereNonAlloc` 기반 범위 탐색
- 다중 Collider 대상의 중복 피해 방지
- Enemy Health와 사망 상태 구현
- 이벤트 기반 Enemy Health Bar 갱신
- Skill Cooldown UI와 범위 Indicator 구현
- 카메라 기준 이동과 스킬 성공 시 대상 방향 전환

## 1.4 제출 코드

| 폴더 | 주요 파일 | 확인 가능한 내용 |
| --- | --- | --- |
| `SkillDataRuntimeSystem` | `SOSkill.cs`, `SkillRuntime.cs` | 정적 설정 데이터와 플레이 중 상태 분리 |
| `SkillExecutionSystem` | `PlayerSkillController.cs`, `SkillExecutor.cs`, `DotStatusEffect.cs` | 사용 가능 상태 검사, 대상 탐색, 실행 성공 기준, 효과 적용 |
| `CombatFeedbackSystem` | `EnemyHealth.cs`, Presenter 및 UI 파일 | 전투 상태와 화면 표현의 책임 분리 |
| `PlayerControlSystem` | `PlayerMovement.cs`, `FollowCamera.cs` | 카메라 기준 이동과 스킬 방향 전환 연동 |

이 저장소에는 검토용 C# 코드와 기술 문서를 담았습니다. 캐릭터 모델·애니메이션·아이콘은 외부 리소스를 사용했습니다. 강의 학습, 코드 적용과 재검증 과정은 [AI 협업과 기능 검증](./docs/AI_ASSISTED_DEVELOPMENT.md)에 정리했습니다.

## 1.5 대표적인 설계 및 검증

- 동일한 Skill Asset을 여러 슬롯에서 참조해도 쿨타임 상태가 공유되지 않도록 Runtime 객체 분리
- 단일 대상 스킬에서 대상 없음 또는 사거리 초과 시 실행 실패와 쿨타임 미적용
- 자기 중심 범위 스킬은 적중 대상이 없어도 스킬 자체가 실행되므로 쿨타임 적용
- 사망한 대상을 신규 Target 후보에서 제외
- 하나의 Enemy가 여러 Collider를 보유해도 `EnemyHealth` 기준으로 피해 1회 적용
- DoT 재적용 시 기존 Coroutine을 종료하고 새로운 지속 시간으로 갱신
- 실제 쿨타임 상태와 UI 표시가 동일한 Runtime 값을 참조하도록 구성

---

# 2. <필연과 우연>

## 2.1 프로젝트 정보

| 항목 | 내용 |
| --- | --- |
| 개발 형태 | 6인 공동개발 |
| 담당 역할 | Client / System Programmer |
| 담당 기간 | 2024.03 ~ 2026.01 |
| 주요 기술 | Unity, C#, UI Event System, Coroutine, AudioSource |
| 결과 | STOVE·App Store 출시, BIC·Beaver Rocks 전시 |

## 2.2 기여 비중

| 기준 | 비중 | 산정 근거 |
| --- | --- | --- |
| 전체 프로젝트 기준 | **약 20%** | 기획·개발·아트·사운드 등 전체 업무를 포함한 실제 역할 분담 기준 |
| 개발 파트 기준 | **약 45%** | 퍼즐·행동력·상호작용·사운드 시스템과 QA 범위 기준 |
| 제출 파일 범위 | 담당 파일 선별 | 지원자가 작성하거나 수정한 파일 |

## 2.3 직접 담당한 기능

- 반짇고리 드래그 앤 드롭 퍼즐
- UI 좌표 변환, 최근접 DropZone과 Row Constraint 판정
- Dictionary 기반 퍼즐 정답 상태 관리
- `ActionPointManager` 기반 행동력·날짜 진행
- Room별 행동력 규칙을 하위 클래스로 분리
- 상호작용 오브젝트와 단서 획득 로직
- SFX 우선순위, 예약 채널, Round-robin과 Click Debounce
- Room1·Room2·멀티엔딩 진행 QA
- 출시·전시 환경의 입력·상태·사운드 문제 개선
- 시퀀스 수정과 확인 항목 Notion 문서화

## 2.4 제출 코드

| 폴더 | 주요 파일 | 확인 가능한 내용 |
| --- | --- | --- |
| `ActionPointSystem` | `ActionPointManager.cs`, Room별 클래스 | 공통 상태 흐름과 예외 규칙 분리 |
| `PuzzleDragAndDropSystem` | `SewingBoxBead.cs`, `SewingBoxPuzzle.cs` | 입력 좌표, 유효성 판정, 정답 관리 |
| `InteractionObjectSystem` | `EventObject.cs`, 개별 오브젝트 | 공통 상호작용 진입점과 개별 동작 |
| `SFXPriorityChannelSystem` | `SoundPlayer.cs` | 한정된 채널의 우선순위 할당과 포화 대응 |

## 2.5 협업 경계

- 전체 스토리, 아트, 사운드 리소스 제작과 일부 클라이언트 기능은 다른 팀원이 담당했습니다.
- 제출 코드는 제가 구현하거나 직접 수정한 기능을 선별했습니다. 필연과 우연의 AI 활용 범위는 상단 표에 구분했습니다.
- Scene·Prefab·데이터와 다른 Manager에 대한 의존성은 각 폴더 README에 명시했습니다.

### 저장 데이터와 일시적 실행 상태

- 저장 대상이었던 `RefillHeartsOrEndDay`가 중단·재개 이후 `true`로 복원되면서 일반 대화 종료에도 귀가 이벤트가 실행되는 오류를 수정했습니다. 값을 저장 변수에서 `ActionPointManager` 런타임 필드로 옮기고 초기화했습니다. [커밋](https://github.com/ollan365/Fate/commit/5fdaa5808734)
- 대화 ID·확대 화면·잠금장치·선택한 ZoomView를 저장·복원하도록 수정하고, 비활성 자식의 `CanvasGroup` 탐색을 보완했습니다. [커밋](https://github.com/ollan365/Fate/commit/a5b8c038d388)
- Room2 마지막 날 대화 종료 시 플래그를 해제하지 않아 반복 호출되던 문제를 `EventEndRoom2` 호출 뒤 상태 초기화로 수정했습니다. [커밋](https://github.com/ollan365/Fate/commit/4beb4876e631)
- `ZoomView.Awake()`의 초기 비활성화가 등록을 방해하던 경로를 수정하고, `Doors`의 상태별 활성화 처리를 정리했습니다. [커밋](https://github.com/ollan365/Fate/commit/79ac17a941bb)

## 2.6 대표적인 문제 해결

- 빠른 연속 클릭의 행동력 중복 차감 → 상태 기반 요청 차단
- 비정상 DropZone 배치 → 좌표 변환·최근접 탐색·행 제약 검사
- Room별 예외 누적 → 추상 클래스와 하위 규칙 분리
- 반복 클릭음의 채널 점유 → Low/High 정책, 예약 채널과 Voice Stealing
- 저장 복원 이후 상태·UI 불일치 → 날짜 인덱스와 오브젝트 상태 복원 보완

---

# 3. <네 발자국>

## 3.1 프로젝트 정보

| 항목 | 내용 |
| --- | --- |
| 개발 형태 | 4인 공동개발 |
| 담당 역할 | Main Client Programmer / Initial Concept Planning |
| 담당 기간 | 2025.03 ~ 2026.02 |
| 주요 기술 | Unity, C#, CSV, Dictionary, Newtonsoft.Json, UnityWebRequest, PlayerPrefs |
| 결과 | 2026.02 STOVE 출시, 2026.04까지 후속 연구 진행, 관련 학술지 논문 제1저자 |

## 3.2 기여 비중

| 기준 | 비중 | 산정 근거 |
| --- | --- | --- |
| 전체 프로젝트 기준 | **약 45%** | 기획·개발·아트 등 전체 업무를 포함한 실제 역할 분담 기준 |
| 개발 파트 기준 | **약 60%** | 클라이언트 시스템 설계, 구현, 유지보수, 테스트 범위 기준 |
| 제출 파일 범위 | 담당 파일 선별 | 지원자가 작성하거나 수정한 파일 |

## 3.3 직접 담당한 기능

- CSV 기반 대사·선택지·이벤트·결과 데이터 구조
- `DialogueManager`와 Dialogue Queue
- `EventManager / ResultManager` 실행 파이프라인
- AND / OR 조건 판정과 Instant / Sequential 실행 모드
- 선택·조사 결과와 멀티엔딩 분기 상태 관리
- Newtonsoft.Json 기반 Save/Load
- 임시 파일·`File.Replace`·`.bak` 백업과 예외 상황의 대체 저장 경로
- 사용자 행동 로그 수집, 중복 방지와 Retry Queue
- 출시·실험 빌드 기능 점검
- 시스템 구조와 사용자 테스트 결과 문서화

## 3.4 제출 코드

| 폴더 | 주요 파일 | 확인 가능한 내용 |
| --- | --- | --- |
| `DialogueSystem` | `DialogueManager.cs`, `KoreanJosa.cs` | Queue 기반 대사 요청 순서 제어 |
| `EventResultSystem` | `EventManager.cs`, `ResultManager.cs` | 데이터 기반 조건 판정과 결과 실행 |
| `SaveSystem` | `SaveManager.cs` | 임시 파일·백업, 타입 보존, 대체 저장 경로 |
| `LogSystem` | Queue/Reporter/Types 파일 | 로그 식별, 실패 보존과 재전송 |

## 3.5 협업 경계

- 아트 리소스와 캐릭터 애니메이션은 다른 팀원이 담당했습니다.
- 일부 콘텐츠 데이터는 팀 기획 논의를 바탕으로 공동 작성했습니다.
- 팀 저장소 전체 코드가 아니라 지원자가 구현·수정에 참여한 클라이언트 시스템 파일만 선별했습니다. 네 발자국의 AI 활용 범위는 상단 표에 명시했습니다.
- 원본 프로젝트에 필요한 의존성은 시스템별 README에 정리했습니다.

### 화면 상태·표시 데이터 수정

- 씬 전환 중 Fade/Blink Coroutine과 `CanvasGroup` 상태가 남는 문제를 `sceneLoaded` 시점의 중단·초기화로 수정했습니다. [커밋](https://github.com/zen0113/FourFootsteps/commit/d03701bc51f6)
- 기억 퍼즐의 CSV 원문과 화면 표시용 텍스트를 분리해 현재 플레이어·고양이 이름으로 치환하도록 변경했습니다. [커밋](https://github.com/zen0113/FourFootsteps/commit/d765f63f403f)
- 대사 빠른 출력 후 타자 속도가 정상 복원되지 않는 문제를 기본·빠른 속도 상수 분리로 수정했습니다. [커밋](https://github.com/zen0113/FourFootsteps/commit/3f386c75417b)

### 별도 연구용 로그 수집 브랜치

정식 출시용 `main`에 병합하지 않은 [`event-log-tracking` 브랜치](https://github.com/zen0113/FourFootsteps/tree/event-log-tracking)에서 연구용 로그를 구현했습니다. 회차별 `runId`, `eventId`, 실패 로그 대기열·재전송, 엔딩과 책임지수 수집을 다뤘습니다. [대표 커밋](https://github.com/zen0113/FourFootsteps/commit/ffd6d1ecc22c) · [상세 기술 문서](./05_SourceCode/02_FourFootsteps_DataDrivenSystems/LogSystem/README.md)

## 3.6 대표적인 문제 해결

- 대사 동시 호출 충돌 → Dialogue Queue 도입
- 결과 실행 순서 충돌 → Instant / Sequential 모드 분리
- 저장 파일 교체 중 오류 대응 → 임시 파일·백업·대체 저장 경로 추가
- 복합 타입 역직렬화 실패 → 전용 직렬화와 fallback 복구
- 로그 중복·소실 → RunID/eventId와 Retry Queue 적용
- UnityEvent 씬 경계 참조 → ScriptableObject Command 구조로 개선

---

# 4. <Hey Cheese!>

## 4.1 프로젝트 정보

| 항목 | 내용 |
| --- | --- |
| 개발 형태 | 4인 공동개발 |
| 담당 역할 | Mini-game Client Programmer |
| 담당 기간 | 2025.03 ~ 2025.07 |
| 주요 기술 | Unity, C#, Touch Input, Coroutine, UGUI |
| 결과 | Android 파일럿 테스트 빌드, JCCT 논문 제3저자 |

## 4.2 기여 비중

| 기준 | 비중 | 산정 근거 |
| --- | --- | --- |
| 전체 프로젝트 기준 | **약 20%** | 기획·개발 등 전체 역할 분담 기준 |
| 개발 파트 기준 | **약 25%** | 담당 미니게임 구현과 테스트 빌드 대응 범위 기준 |
| 제출 파일 범위 | 담당 파일 선별 | 지원자가 작성하거나 수정한 파일 |

## 4.3 직접 담당한 기능

- 숨바꼭질, 음식 선택 / 식탁 정리, 달리기, 춤추기 등 4종 미니게임
- 모바일 터치 입력과 오브젝트 상호작용
- 미니게임 시작·진행·완료·재시작·복귀 흐름
- 미니게임별 진행 및 완료 조건
- Coroutine 기반 카운트다운, 제한 시간과 이동 연출
- Slider, Text, Sprite 기반 상태 피드백
- Android 테스트 빌드 기능 점검
- `SoundPlayer.cs`에서 TTS 다운로드 오류·빈 응답·AudioClip 생성 실패 검사 및 오류 시 재생 중단
- `ReadText` 입력 문자열의 `Regex` 특수문자 필터 추가
- TTS·터치 효과음 AudioSource와 설정 슬라이더 연동
- 사용자 테스트 결과 정리와 논문 작성 참여

## 4.4 제출 코드

| 파일 | 확인 가능한 내용 |
| --- | --- |
| `MiniGameManager.cs` | 미니게임 공통 시작·완료·복귀 흐름 |
| `MiniGame2_2Manager.cs` | List/Dictionary 기반 작업 상태와 완료 조건 |
| `MiniGame3Manager.cs` | 카운트다운, 진행 Slider와 클리어 조건 |
| `MiniGame4Manager.cs` | 터치 유지, 진행도, 랜덤 방해와 재시작 |
| `PlayerController.cs` | 터치 입력, 이동과 Burst 처리 |
| `ScrollingBackground.cs` | 플레이 상태와 배경 스크롤 연결 |

별도 팀 원본 커밋: [`SoundPlayer.cs` TTS 요청/클립 유효성 검사·볼륨·터치 효과음](https://github.com/limce106/HeyCheese/commit/ede1a0ea0e57b75a97f5960897cef7604aab5b56), [`ReadText` 정규식 전처리](https://github.com/limce106/HeyCheese/commit/f910954d3ae2431e30a35b2635372142496dc249).

## 4.5 협업 경계

- 얼굴 인식 API의 최초 구현과 AR 기능은 제 담당이 아닙니다. 촬영 후 분석 호출 순서 수정 및 SoundPlayer의 TTS 오류 처리·음향 설정 연결은 제 커밋에서 확인됩니다.
- 아트 리소스와 전체 에피소드 기획은 팀 협업 결과입니다.
- 개인 포트폴리오 선별 코드에는 미니게임 파일을 수록했고, TTS 관련 수정 사항은 팀 원본 GitHub 커밋으로 연결했습니다.

### 카메라 촬영과 표정 분석 처리 순서

기존 감정 분석 API를 새로 구현한 것이 아니라, 사진 저장 완료 콜백 뒤에 표정 탐색 패널 표시와 `DetectEmotionFromFile()` 호출이 이어지도록 수정했습니다. [커밋](https://github.com/limce106/HeyCheese/commit/d9ef99c22f00) · [PR #71](https://github.com/limce106/HeyCheese/pull/71)

설정창 반복 입력 후 `Time.timeScale`이 0으로 남는 문제는 설정창의 활성 상태와 버튼 입력 흐름을 점검해 수정했습니다. [PR #71](https://github.com/limce106/HeyCheese/pull/71)

## 4.6 대표적인 검증 경험

- 실제 Android 기기에서 입력, 진행 상태와 완료 흐름 확인
- 반복 조작과 상태 초기화 확인
- 일반 초등학생 30명 파일럿 테스트 결과를 바탕으로 난이도와 피드백 검토
- 목표 사용자와 테스트 집단의 차이를 연구 한계로 명시

---

# 5. Unity QA Companion — QA 도구 설계

## 5.1 프로젝트 정보

| 항목 | 내용 |
| --- | --- |
| 개발 형태 | 개인 프로젝트 (AI 보조 개발 / QA 워크플로 도구) |
| 담당 역할 | Solo Developer (Workflow & Specification Design) |
| 담당 기간 | 2026 |
| 주요 기술 | HTML, CSS, JavaScript, LocalStorage, Prompt Specification, JSON Validation |
| 외부 링크 | [GitHub Repository](https://github.com/jieundino/Unity-QA-Companion) · [Live Preview (Vercel)](https://unity-qa-companion.vercel.app/) · [기술 노트](./03_Technical_Notes/06_UnityQACompanion_AI_Workflow.md) |

## 5.2 포트폴리오 내 포함 기준 및 구분

- `05_SourceCode/`에는 팀 게임에서 직접 담당한 코드와 AI 코드 생성 도움을 받은 개인 스킬 프로토타입을 구분하여 수록했습니다. 웹 기반 QA 도구인 Unity QA Companion의 코드는 [별도 저장소](https://github.com/jieundino/Unity-QA-Companion)에 있습니다.
- 이슈 기록에서 테스트 케이스를 만들고 실행 결과와 버그 리포트를 연결하는 과정은 [기술 노트](./03_Technical_Notes/06_UnityQACompanion_AI_Workflow.md)에 정리했습니다. 실제 빌드의 테스트 판정은 사람이 수행합니다.

## 5.3 담당 작업과 AI 활용

| 구분 | 상세 내용 |
| --- | --- |
| **지원자 직접 설계·검증 범위** | - `<네 발자국>` 등 Unity 프로젝트 QA 흐름(`Issues.md` → 테스트 케이스 전환 → 빌드 실행 기록 → 버그 리포트 → 수정 요청 초안) 정의<br>- 이슈·테스트 케이스·실행 이력·버그 리포트 간 데이터 스키마 및 참조 관계 설계<br>- 외부 AI 도구에서 일관된 결과를 얻기 위한 테스트 케이스 생성 프롬프트 템플릿 명세화<br>- 잘못된 Markdown/JSON 입력, 필수 항목 누락, 중복 데이터 등 예외 조건 정의 및 방어 검증<br>- `<네 발자국>` 실제 이슈 데이터를 활용한 전체 워크플로 통합 검증 |
| **AI 개발 도구 활용 범위** | - 단계별 기능 명세에 따른 HTML/CSS/JavaScript UI 및 로컬 저장소 처리 코드 생성·수정 보조<br>- 파서 및 유효성 검사 로직 구현 보조와 리팩터링 |

---

# 6. 읽어볼래 — 서비스 통합

2026.11–12 · 6인 팀 · PM / 데이터 담당

- 도서 키워드 정제, 표준 키워드 200개 선정 및 취향 버튼 매핑
- 추천 정책 및 API 연동 조율, 통합 테스트 결과 취합
- Azure VM 디스크 30GiB → 64GiB 확장, Docker 이미지 교체 및 기능 확인

BGE-M3와 LightGBM은 팀 서비스의 기술 구성입니다. 모델 전체의 직접 개발을 주장하지 않으며, 팀 소스코드와 원천 데이터는 수록하지 않았습니다.

[담당 업무와 배포 사례](./03_Technical_Notes/07_Readable_Service_Integration.md)

---

# 7. 전체 기여 범위 요약

| 프로젝트 | 분류 | 개발 형태 | 핵심 담당 영역 | 제출 C# 코드 범위 |
| --- | --- | --- | --- | --- |
| Unity Skill Logic Prototype | Unity C# Client | 개인 프로젝트·AI 보조 | 스킬 데이터·상태·검증·실행·피드백 구조 / 직접 Unity QA | 미산정 (AI 생성 코드 포함) |
| 네 발자국 | Unity C# Client | 공동개발 | 데이터 기반 이벤트, Save/Load, 로그 안정성 | 담당 파일 선별 |
| 필연과 우연 | Unity C# Client | 공동개발 | 상태 기반 진행, 퍼즐 입력, 상호작용, SFX 채널 | 담당 파일 선별 |
| Hey Cheese! | Unity C# Client | 공동개발 | 미니게임 입력, 조건 판정, 상태 피드백 | 담당 파일 선별 |
| Unity QA Companion | QA Workflow Tool (Web) | 개인 프로젝트 | QA 파이프라인 설계, 프롬프트 명세화, 스키마·예외 검증 | 별도 저장소 분리 ([GitHub](https://github.com/jieundino/Unity-QA-Companion)) |
| 읽어볼래 | AI 추천 웹 서비스 | 6인 팀 | PM, 데이터 정제, API 연동 확인, 배포 및 통합 검증 | C# 코드 없음 / 기술 문서 |

## 대학 C++ 실습 자료 (2021년 2학기)

[전공 실습 아카이브](./06_CPP_Fundamentals/)는 학부 과제 보고서 11개에서 정리한 콘솔 예제 19개입니다. 연산자 오버로딩, 상속 및 순수 가상 함수 실습도 포함합니다. 현재 공개용 코드 정리 및 컴파일 확인에는 AI를 활용했습니다. 상용 C++ 게임 개발 경험 또는 신규 개인 게임 프로젝트로 분류하지 않습니다.
