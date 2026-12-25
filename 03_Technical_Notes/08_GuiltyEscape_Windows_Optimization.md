# Guilty Escape — Windows Player 최적화 및 검증 (2026.12)

> Unity 2022.3.62f2 · Windows x64 / D3D11 · 개인 리메이크 진행 중. 2022년 팀 제작 원본은 보존하고 개인 리메이크 저장소에서 분석·수정하고 2026.12.26 기준 `main`에 반영했습니다.

## 문제를 어떻게 좁혔는가

Windows Player 기준선에서 Smartphone 텍스처 6개의 Native Size 합계가 107.00 MiB였습니다. 그중 본체 5개는 2048² 비압축 자원이었습니다. 책 미니게임에서는 `BookGameTimer.Update()`가 매 프레임 `float.ToString()`과 UI 텍스트 대입을 실행했습니다. 자원 크기는 Player에서, 불필요한 문자열 호출은 소스에서 각각 확인했습니다.

## 초기 변경과 검증 (12/20)

| 항목 | 기존 | 변경 후 | 해석 |
| --- | ---: | ---: | --- |
| Smartphone 6개 Native Size 합계 | 107.00 MiB | 27.00 MiB | −80.00 MiB (−74.76%), 메인 씬 Texture2D 크기 합계도 같은 바이트만큼 감소 |
| Release 배포 파일 크기 | 1,067,052,864 B | 994,366,402 B | −72,686,462 B (−6.81%) |
| 책 씬 GC Alloc/frame p50 | 88 B | 50 B | −38 B (기존 Development 기준선 대비 변경 후 240프레임 1회) |
| 책 씬 GC Alloc/frame p95 | 214 B | 178 B | −36 B |
| 책 씬 GC Alloc/frame p99 | 260 B | 300 B | +40 B. 모든 구간의 할당 개선은 입증되지 않음 |
| Release 타이틀 PresentMon p50 | 6.057 ms | 6.056 ms | 사실상 동일; FPS 향상 주장 불가 |
| Release 타이틀 Private Bytes | 336.4 MiB | 337.46 MiB | 전체 프로세스 메모리 감소 주장 불가 |

- 텍스처: `Assets/Prefabs/Smartphone/`의 본체 5개 Standalone override를 색상·AO·마스크·specular **BC7**, 노멀 **BC5**로 변경. 2048 해상도·mipmaps 유지, 화면 DXT1은 그대로 유지했습니다. Development Player에서 실제 로드 포맷과 mip 수준 확인. 근접 렌더 비교는 수행했으나 Release 게임 내 단서 판독은 미검증입니다.
- 타이머: `Assets/Scripts/BookGameTimer.cs`의 UI 갱신을 **정수 초 변경 시점**으로 제한했습니다. 제한 시간·씬 복귀 로직은 유지했지만 표시는 소수 초에서 올림한 정수 초로 바뀌었습니다. 후속 Development C 3회에서 20초 진행·0초 패널·서재 복귀를 확인했습니다. 전체 UI 회귀는 남아 있습니다.
- 의심 구간을 곧바로 고치지 않았습니다. 씬 복귀 시 Private Bytes 증가를 누수로 확정하지 않았고, BulletSpawner의 Instantiate/Destroy가 실제 병목이라는 근거가 없어 Pooling을 추가하지 않았습니다.

## 후속 분석: 초기 p99 증가 재검증 및 TimerControl 최적화 (12/25–26)

초기 240프레임에서 p99가 260→300 B로 증가했습니다. 이 단일 측정의 원인을 단정하지 않고, 동일 Smartphone 압축을 유지한 A(이전 BookGameTimer)와 B(정수 초 변경 시 갱신)를 준비했습니다. 기존 Manager 초기화 후 StudyRoom/Bookgame으로 진입하는 별도 진단 빌드를 사용하고, 직접 걷기·소수 점프, 무입력, 걷기·다수 점프 조건을 각각 1회씩 실행했습니다.

| 입력 조건 (타이머 약 2~20초) | p99 A→B (B/frame) | Total A→B (B) |
| --- | ---: | ---: |
| 걷기·점프 1~2회 | 302→274 | 330,660→206,322 |
| 무입력 | 320→282 | 331,052→205,964 |
| 걷기·다수 점프 | 318→282 | 335,786→210,646 |

세 조건 모두 초기 p99 증가 방향은 재현되지 않았습니다. 입력 타이밍까지 동일한 것은 아니며, 초기 증가 원인은 미확정입니다.

### GC.Alloc 호출 스택 진단과 최소 수정

- 별도 B RAW 2개(각 300프레임)에서 `TimerControl.Update`의 600건/15,000 B씩, 매 프레임 2건/50 B를 확인했습니다. 해석된 `Int32.ToString → Number.FormatInt32` 경로와 분·초 문자열 생성 코드가 대응했습니다.
- 책 생성·충돌 관련 할당 및 0초 패널 활성화 프레임 전체 78,674 B(Text.OnEnable, TextGenerator, UI 메시 재구성)도 확인했습니다. Destroy 단독 원인 또는 반복 대규모 할당으로 일반화하지 않았습니다.
- C는 B에서 `TimerControl.cs`만 수정했습니다. 마지막 표시 분·초를 -1로 초기화하고 값이 달라질 때만 각각 ToString 및 Text 대입을 실행합니다. 기존 시간 계산·표시 형식·만료 로직을 유지했습니다. 풀링·0초 UI·이동 코드는 변경하지 않았습니다.

### 최종 A/B/C 정량 비교

| 무입력 Bookgame 약 2~20초 | A | B | C |
| --- | ---: | ---: | ---: |
| p50 (B/frame) | 88 | 50 | 0 |
| p95 (B/frame) | 216 | 178 | 128 |
| p99 (B/frame) | 320 | 282 | 214 |
| total (B) | 331,052 | 205,964 | 58,082 |

A/B 각 1회, C 동일 조건 3회 실행별 통계 중앙값(표본 통합 분위수 아님). A→C total **82.46% 감소**, B→C **71.80% 감소**. C 실행별 진행 total은 58,082 / 58,082 / 58,044 B, p99는 214 / 214 / 208 B입니다. C 3회차 max 708 B는 B 698 B보다 높았습니다. B→C 240프레임 total은 13,164→1,190 B(90.96%), 진입 포함 약 0~20초는 270,372→106,204 B(60.72%)입니다. 중복 구간이므로 합산하지 않습니다.

정량 측정: Unity 2022.3.62f2 Development WindowsPlayer, RX6600/D3D11, 1280×720 Ultra, VSync 1, 165 Hz, seed 12345, 동일 계측 코드. ProfilerRecorder의 GC Allocated In Frame을 사전 할당 버퍼에 기록하고 종료 후 CSV 출력; lag=1 교정, 누락·무효 표본 검사. Deep Profile/Allocation Call Stacks OFF. 호출 스택 ON 진단은 정량 비교와 분리했습니다.

C 3회에서 20초·0초·서재 복귀를 확인했고 최소 Unity 스텁으로 TimerControl 변경 전후 60,100회 Update의 시간·표시·isEnd 동등성을 확인했습니다. 실제 Player 전역 10분 만료, 전체 GameClear, 스마트폰 상호작용, 모든 일시정지·표시 조건은 미검증입니다. 0초 UI max 78,624 B는 남아 있습니다. p50=0은 모든 프레임 또는 게임 전체 무할당을 의미하지 않으며, FPS 향상·통계적 유의성을 주장하지 않습니다.

## 측정 범위 및 미완료 항목

- 환경: Ryzen 7 5800X, Radeon RX 6600, 1280×720 Ultra, VSync 1, 165 Hz. Editor/Profiler 종료 후 Windows Player 관측.
- 이전 Release 기준선은 **3회 중앙값**, 변경 후 Release는 **타이틀 안정 구간 1회**. 변경 후 Release 메인 게임 진입은 완료하지 못했습니다. 전체 게임 FPS, 장시간 메모리 유지 및 최종 GameClear 회귀는 **미검증**입니다.
- 최종 Development에서 `GameStart → Game Main Scene → StudyRoom → Bookgame → StudyRoom → Game Main Scene → GameStart` 제어 경로는 1회 완료했습니다. 수동 퍼즐 전체 통과를 대체하지 않습니다.
- GPU VRAM과 `Profiler.GetRuntimeMemorySizeLong`의 Native Object 크기 합계는 다른 지표이며, 프레임 제시 간격을 GPU 처리 시간으로 해석하지 않았습니다.

## AI 도구 활용과 검증 책임

Codex CLI를 텍스처 import 설정·타이머 최소 변경, 분리 빌드, 측정 집계와 보고서 초안에 활용했습니다. 프로젝트 범위와 기준선 제공, 원본 보존, 수정 대상 선정 및 결과 검토는 개인 프로젝트 작업 범위입니다. 자동화가 수행한 시험과 실제 수동 플레이 검증을 구별합니다. 후속 작업에서는 개인이 A/B 입력 조건과 C 반복 측정 범위를 결정하고 직접 플레이·검토했으며, Codex가 진단 빌드, 계측·캡처 분석, TimerControl 최소 수정 및 기록을 지원했습니다.

**토큰 사용량 및 절감률:** 해당 프로젝트 보고서에는 세션별 input/output/cached 토큰, 비교 기준선 또는 동일 작업의 비절약 설정 실측값이 없습니다. 따라서 *총 토큰 사용량, 절감 토큰 수, 절감률을 산정할 수 없습니다.* 기존 측정 자료 재사용, 항목별 변경 후 1회 계측, 불필요한 Pooling 미구현 등은 **작업 절차**이지 계측된 토큰 절감 성과가 아닙니다.

**로컬 저장공간 정리:** 로컬 작업 폴더의 재생성 가능한 Library/UPM/Temp 6곳을 정리하여 **23.15 → 12.33 GiB (10.82 GiB 확보)**. 게임 런타임의 메모리 감소와는 별개입니다.

## 코드와 근거

- [개인 리메이크 저장소 (main)](https://github.com/jieundino/Unity-3d-game-remake/tree/main)
- [텍스처 import 변경 커밋](https://github.com/jieundino/Unity-3d-game-remake/commit/24abb277d04a4bae00baa7e1e769e44eeecb8839)
- [BookGameTimer 변경 커밋](https://github.com/jieundino/Unity-3d-game-remake/commit/6b8281a24363a7f4a2d2666d9dfec1f42735dc01)
- [TimerControl 변경 커밋](https://github.com/jieundino/Unity-3d-game-remake/commit/91875033b2ea920d602d3e5134822cd3ee3fec49)
- [TimerControl.cs](https://github.com/jieundino/Unity-3d-game-remake/blob/main/Assets/Scripts/TimerControl.cs)
- [최적화 종합 기록](https://github.com/jieundino/Unity-3d-game-remake/blob/main/docs/optimization/README.md)
- [A/B 입력 조건별 비교](https://github.com/jieundino/Unity-3d-game-remake/blob/main/docs/optimization/Bookgame-GC-AB-followup.md)
- [GC.Alloc 호출 스택 진단](https://github.com/jieundino/Unity-3d-game-remake/blob/main/docs/optimization/Bookgame-GC-CallStacks.md)
- [B/C 실행별 결과](https://github.com/jieundino/Unity-3d-game-remake/blob/main/docs/optimization/Bookgame-GC-BC-results.md)

원시 CSV/RAW·빌드는 별도 로컬 측정 폴더에 보존되어 있으며 Git에 포함하지 않았습니다. 공개 문서는 측정 요약과 캡처 식별자를 제공합니다.

**후속:** 이번 GC 분석은 종료하고 전체 게임 기능 회귀를 별도 검증합니다. 이동 정지 지연은 독립 이슈이며 추가 성능 최적화는 근거가 생길 때 검토합니다.
