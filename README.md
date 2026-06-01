# PiplupOpenGL

OpenGL/freeglut 기반 3D 펭도리 캐릭터 모델링 프로젝트입니다.

## 개발 환경

- Windows
- Visual Studio 2022
- x64 구성
- freeglut 3.0.0 MSVC Package

## 파일 구성

```text
PiplupOpenGL/
├─ main.cpp              # 프로그램 진입점과 GLUT 콜백 등록
├─ App.h / App.cpp       # OpenGL 초기화, 조명, 카메라, 키보드/마우스 입력
├─ PiplupModel.h / .cpp  # 펭도리 캐릭터 부품 모델링과 조립
├─ Geometry.h / .cpp     # 원점 기준 기본 도형 유틸리티
├─ Texture.h / .cpp      # Windows BMP 리소스를 OpenGL 텍스처로 변환
├─ resource.h            # 리소스 ID
├─ PiplupOpenGL.rc       # BITMAP 리소스 등록
└─ piplup_face.bmp       # 얼굴 텍스처 리소스
```

## Visual Studio에 추가해야 할 파일

솔루션 탐색기에서 `소스 파일`에 다음 파일을 추가합니다.

- `main.cpp`
- `App.cpp`
- `PiplupModel.cpp`
- `Geometry.cpp`
- `Texture.cpp`

`헤더 파일`에 다음 파일을 추가합니다.

- `App.h`
- `PiplupModel.h`
- `Geometry.h`
- `Texture.h`
- `resource.h`

`리소스 파일`에는 기존처럼 다음 파일이 있어야 합니다.

- `PiplupOpenGL.rc`
- `piplup_face.bmp`

## 리소스 확인

`PiplupOpenGL.rc` 안에 다음과 같은 BITMAP 등록이 있어야 합니다.

```rc
IDB_PIPLUP_FACE BITMAP "piplup_face.bmp"
```

빌드 시 `RC2135: file not found: piplup_face.bmp`가 발생하면 `.rc` 파일과 `piplup_face.bmp`가 같은 프로젝트 폴더에 있는지 확인합니다.

## 조작법

- 마우스 왼쪽 드래그: 캐릭터 3D 회전
- `a`: zoom-in
- `z`: zoom-out
- `ESC`: 종료
