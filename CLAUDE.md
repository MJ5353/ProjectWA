# ProjectWA 작업 규칙

최종 수정: 26.12.21

UE 5.9 Third Person C++ 템플릿 기반의 와이어 공중 액션 프로젝트다.
구현 범위와 진행 상황은 [ProjectWA 계획](https://github.com/MJ5353/Goals/blob/main/Job_Portfolio/plan_ProjectWA.md)에서 확인한다.

## Git
- 로컬에서는 대장이 요청할 때만 ProjectWA를 커밋·푸시한다.
  - 작전 단계별 커밋·푸시는 Goals와 Records에만 적용한다.
- 기본 브랜치는 `main`이다. 브랜치·PR은 요청이 있을 때 이름과 목적을 먼저 합의한다.
- 커밋 메시지는 한국어로 변경 내용과 이유를 쓰고 파일명·클래스명은 원문을 유지한다.
- 작업한 경로만 스테이징한다. `Config/DefaultEngine.ini`의 Android File Server `SecurityToken`은 로컬에만 둔다.
- 새로 복제하면 저장소 루트에서 Git Bash로 `git lfs install --local`을 실행한다.
  - 이어서 `sh Tools/GitHooks/install-hooks.sh`로 커밋 훅을 설치한다.
  - `Tools/GitHooks/pre-commit`을 고치면 설치 스크립트를 다시 실행한다.

## 에셋
- 직접 만든 블루프린트·입력·애니메이션·맵은 `Content/ProjectWA/`에 둔다. 외부 에셋을 참조만 하는 자체 제작물도 여기에 둔다.
- 외부 에셋과 이를 복제·리타겟·베이크한 결과물은 `Content/ThirdParty/`에 두고 Git에서 제외한다.
- 기존 ThirdPerson·Combat 템플릿은 원래 경로에 유지한다.
- 맵을 변경할 때는 관련 `__ExternalActors__`와 `__ExternalObjects__`도 함께 확인한다.
- 추적하는 `.uasset`과 `.umap`은 Git LFS로 관리한다. `Content/Developers/`와 `Content/Collections/`는 제외한다.

## Unreal C++
- C++ 작업 전에 `C:\Users\PC\Desktop\Records\_AI\Rules\code_style_cpp.md`를 읽고 따른다.
  - 로컬 원본이 없으면 [GitHub의 공통 C++ 규약](https://github.com/MJ5353/Records/blob/main/_AI/Rules/code_style_cpp.md)을 참조한다.
- 클래스·구조체·열거형은 Unreal 타입 접두사 뒤에 `WA`를 붙인다.
  - 예: `AWACharacter`, `UWAWireComponent`, `FWAWireData`, `EWAState`
- 파일명은 Unreal 타입 접두사를 빼고 `WA`로 시작한다. 예: `WACharacter.h`, `WAWireComponent.cpp`
- 프로젝트·모듈·빌드 타깃 이름에는 `ProjectWA`를 유지하고 API 매크로는 `PROJECTWA_API`를 사용한다.
- 코드 주석은 한국어로 간결하게 쓴다. 저작권·라이선스 고지는 원문을 유지한다.
- 파일 인코딩은 UTF-8(BOM 없음)으로 통일한다.
