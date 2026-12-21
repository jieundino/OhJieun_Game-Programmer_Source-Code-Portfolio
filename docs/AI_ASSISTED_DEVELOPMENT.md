# AI 협업과 기능 검증

## 팀 게임 개발 당시 AI 활용

### 네 발자국 (2025~2026)

코딩 작업의 **약 40~50%**에서 AI 도구를 활용했습니다. 개발 기한 내 기능을 완성하고 다른 기능 구현에 시간을 배분하기 위해 코드 초안과 오류 해결 제안을 참고했습니다. 제안 코드를 프로젝트 구조에 맞게 수정하고, Unity에서 실행하며 오류를 다시 확인했습니다.

[CSV 기반 이벤트 시스템](../03_Technical_Notes/03_FourFootsteps_CSV_Event_System.md) · [씬 전환 UI 초기화 커밋](https://github.com/zen0113/FourFootsteps/commit/d03701bc51f6)

### 필연과 우연 (2024~2026)

코딩 작업의 **약 20~30%**에서 AI 도움을 받았습니다. 날짜가 변경될 때 Day 이미지를 자연스럽게 넘기는 연출 구현 등 막힌 부분이나 컴파일 오류의 관련 코드를 질문하고, 제안을 수정·보완해 프로젝트에 적용했습니다. 모든 코드를 AI에 맡긴 방식은 아닙니다.

[행동력·날짜 진행 시스템](../03_Technical_Notes/01_Fate_ActionPointManager.md) · [상태 복원 오류 커밋](https://github.com/ollan365/Fate/commit/5fdaa5808734)

### Hey Cheese! (2025)

**코드 작성에는 AI를 사용하지 않았습니다.** 시스템 구조와 게임 흐름을 구상할 때 아이디어 정리에 활용했습니다. 미니게임과 SoundPlayer 수정, 카메라·감정 분석 호출 순서 변경은 직접 코드를 작성·수정한 작업입니다.

[카메라·표정 분석 순서 수정](https://github.com/limce106/HeyCheese/commit/d9ef99c22f00) · [TTS 오류 처리 커밋](https://github.com/limce106/HeyCheese/commit/ede1a0ea0e57b75a97f5960897cef7604aab5b56)

위 비율은 코드 줄 수, 커밋 수 또는 AI가 작성한 코드의 비율이 아니라 **AI 도움을 활용한 코딩 작업의 개인 추정 비중**입니다. 프로젝트 기여도(팀 내 역할 분담 기준)와도 다른 지표입니다.

---

## Unity Skill Logic Prototype (2026.07)

인터넷 강의에서 배운 Unity 전투 스킬 구조를 바탕으로 Normal·DoT·Area 스킬을 다루는 개인 프로토타입을 만들었습니다. 기대 동작과 오류 상황을 AI 에이전트에 설명해 코드 생성·수정을 요청했고, 제안받은 코드를 Unity 프로젝트에 적용했습니다.

AI가 작성한 QA 목록 초안에서 점검할 항목을 골라 Unity에서 직접 실행했습니다. 대상이 없거나 사거리 밖에 있을 때의 처리, 쿨타임 중 재사용, 사망 대상 제외, 여러 Collider를 가진 적의 중복 피해, DoT·Area 동작과 UI 상태를 확인했습니다. 기대와 다른 동작이 나오면 수정안을 요청한 뒤 같은 조건에서 다시 실행했습니다. 기술 문서와 검증 기록을 정리할 때도 AI의 도움을 받았습니다.

[스킬 시스템 구조와 기능 검증](../03_Technical_Notes/00_UnitySkillLogicPrototype_Architecture_Verification.md)

## Unity QA Companion (2026)

Unity 프로젝트에서 기록한 이슈를 테스트 케이스, 빌드 실행 기록, 버그 리포트로 이어서 관리하는 웹 도구를 만들었습니다. 이슈와 테스트 기록 사이의 데이터 관계, 필수 필드와 예외 처리 기준을 설계하고 웹 코드 생성·수정에는 AI 코딩 도구를 사용했습니다.

도구는 `Issues.md`에서 선택한 이슈를 테스트 케이스 생성용 프롬프트로 바꿉니다. 외부 AI의 응답을 붙여넣으면 JSON 형식, 필수 필드, 참조 관계를 검사합니다. 사용자는 초안을 검토해 등록한 뒤 실제 빌드를 실행하고 `PASS`, `FAIL`, `BLOCKED`를 직접 판정해 기록합니다.

[QA 워크플로와 검증 규칙](../03_Technical_Notes/06_UnityQACompanion_AI_Workflow.md) · [실행 데모](https://unity-qa-companion.vercel.app/)

[팀 프로젝트에서 맡은 작업](../01_Project_Contribution.md)


## C++ 전공 실습 후속 개선 (2026.12.16)

지원자가 개선을 요청한 Lab 05-1과 Lab 14-1의 별도 개선본은 ChatGPT가 코드 작성, C++17 컴파일 및 sanitizer 실행 검증을 수행했습니다. 기존 과제 원본과 구분하며 지원자의 독립 작성으로 표시하지 않습니다. 이후 지원자가 OnlineGDB에서 개선본을 직접 실행해 확인했습니다. sanitizer 검증은 ChatGPT 환경에서 수행한 결과입니다. [개선 및 검증 기록](../06_CPP_Fundamentals/REVIEW_2026.md)
