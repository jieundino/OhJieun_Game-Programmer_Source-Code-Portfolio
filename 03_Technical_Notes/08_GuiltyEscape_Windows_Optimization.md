# Guilty Escape — Windows Player 최적화 및 검증 (2026.12)

> Unity 2022.3.62f2 · Windows x64 / D3D11 · 개인 리메이크 진행 중. 2022년 팀 제작 원본은 보존하고 개인 저장소의 `perf/guilty-escape-optimization` 브랜치에 변경사항을 기록했습니다.

## 문제를 어떻게 좁혔는가

Windows Player 기준선에서 Smartphone 텍스처 6개의 Native Size 합계가 107.00 MiB였습니다. 그중 본체 5개는 2048² 비압축 자원이었습니다. 책 미니게임에서는 `BookGameTimer.Update()`가 매 프레임 `float.ToString()`과 UI 텍스트 대입을 실행했습니다. 자원 크기는 Player에서, 불필요한 문자열 호출은 소스에서 각각 확인했습니다.

## 변경과 검증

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
- 타이머: `Assets/Scripts/BookGameTimer.cs`의 UI 갱신을 **정수 초 변경 시점**으로 제한했습니다. 제한 시간·씬 복귀 로직은 유지했지만 표시는 소수 초에서 올림한 정수 초로 바뀌었습니다. 실제 플레이 UI 회귀 검증은 남아 있습니다.
- 의심 구간을 곧바로 고치지 않았습니다. 씬 복귀 시 Private Bytes 증가를 누수로 확정하지 않았고, BulletSpawner의 Instantiate/Destroy가 실제 병목이라는 근거가 없어 Pooling을 추가하지 않았습니다.

## 측정 범위 및 미완료 항목

- 환경: Ryzen 7 5800X, Radeon RX 6600, 1280×720 Ultra, VSync 1, 165 Hz. Editor/Profiler 종료 후 Windows Player 관측.
- 이전 Release 기준선은 **3회 중앙값**, 변경 후 Release는 **타이틀 안정 구간 1회**. 변경 후 Release 메인 게임 진입은 완료하지 못했습니다. 전체 게임 FPS, 장시간 메모리 유지 및 최종 GameClear 회귀는 **미검증**입니다.
- 최종 Development에서 `GameStart → Game Main Scene → StudyRoom → Bookgame → StudyRoom → Game Main Scene → GameStart` 제어 경로는 1회 완료했습니다. 수동 퍼즐 전체 통과를 대체하지 않습니다.
- GPU VRAM과 `Profiler.GetRuntimeMemorySizeLong`의 Native Object 크기 합계는 다른 지표이며, 프레임 제시 간격을 GPU 처리 시간으로 해석하지 않았습니다.

## AI 도구 활용과 검증 책임

Codex CLI를 텍스처 import 설정·타이머 최소 변경, 분리 빌드, 측정 집계와 보고서 초안에 활용했습니다. 프로젝트 범위와 기준선 제공, 원본 보존, 수정 대상 선정 및 결과 검토는 개인 프로젝트 작업 범위입니다. 자동화가 수행한 시험과 실제 수동 플레이 검증을 구별합니다.

**토큰 사용량 및 절감률:** 해당 프로젝트 보고서에는 세션별 input/output/cached 토큰, 비교 기준선 또는 동일 작업의 비절약 설정 실측값이 없습니다. 따라서 *총 토큰 사용량, 절감 토큰 수, 절감률을 산정할 수 없습니다.* 기존 측정 자료 재사용, 항목별 변경 후 1회 계측, 불필요한 Pooling 미구현 등은 **작업 절차**이지 계측된 토큰 절감 성과가 아닙니다.

**로컬 저장공간 정리:** `D:\GE`의 재생성 가능한 Library/UPM/Temp 6곳을 정리하여 **23.15 → 12.33 GiB (10.82 GiB 확보)**. 게임 런타임의 메모리 감소와는 별개입니다.

## 코드와 원시 근거

- [최적화 브랜치](https://github.com/jieundino/Unity-3d-game-remake/tree/perf/guilty-escape-optimization)
- [텍스처 import 변경 커밋](https://github.com/jieundino/Unity-3d-game-remake/commit/24abb277d04a4bae00baa7e1e769e44eeecb8839)
- [타이머 변경 커밋](https://github.com/jieundino/Unity-3d-game-remake/commit/6b8281a24363a7f4a2d2666d9dfec1f42735dc01)
- [리메이크 저장소 측정 기록](https://github.com/jieundino/Unity-3d-game-remake/blob/perf/guilty-escape-optimization/docs/optimization/README.md)
- 로컬 원본 데이터(공개 저장소에 포함되지 않을 수 있음): `D:/GE/Logs/Release-FrameRetry/frame-summary.csv`, `D:/GE/Logs/Release-runs.csv`, `D:/GE/PhoneExperiment/Logs/Final/Development-player.log`, `D:/GE/PhoneExperiment/Logs/Final-R01/`.

**후속:** 최종 Release의 실제 퍼즐·휴대폰 상호작용·메인 복귀·재시작·GameClear를 먼저 수동 확인한 뒤 동일 경로 반복 비교가 필요합니다.
