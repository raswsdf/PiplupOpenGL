# PiplupOpenGL

OpenGL/freeglut 기반의 3D 펭도리(Piplup) 캐릭터 모델링 프로젝트입니다.

OpenGL primitive와 간단한 수학적 변형 도형을 사용하여 캐릭터를 구성하고, 머리 부분에는 BMP 텍스처를 적용했습니다.

## 개발 환경

| 항목         | 내용                 |
| ---------- | ------------------ |
| OS         | Windows            |
| IDE        | Visual Studio 2022 |
| 언어         | C++                |
| 그래픽스 라이브러리 | OpenGL             |
| 창/입력 처리    | freeglut           |
| 플랫폼        | x64                |
| 프로젝트 이름    | PiplupOpenGL       |

## 주요 구현 내용

* 펭도리 캐릭터를 3D 객체로 모델링
* `glutSolidSphere`, `glutSolidCube` 기반의 타원체와 박스 도형 사용
* `glTranslatef`, `glRotatef`, `glScalef`를 이용한 각 부위 배치
* 머리, 몸통, 눈, 부리, 날개, 발, 꼬리, 망토 형태 구현
* BMP 텍스처를 Windows 리소스로 등록하여 머리 전체에 적용
* 마우스 드래그를 이용한 캐릭터 회전
* 키보드 입력을 이용한 확대/축소

## 파일 구성

```text
PiplupOpenGL/
├─ README.md
├─ PiplupOpenGL.sln
└─ PiplupOpenGL/
   ├─ main.cpp
   ├─ App.h
   ├─ App.cpp
   ├─ Geometry.h
   ├─ Geometry.cpp
   ├─ PiplupModel.h
   ├─ PiplupModel.cpp
   ├─ Texture.h
   ├─ Texture.cpp
   ├─ resource.h
   ├─ PiplupOpenGL.rc
   ├─ piplup_head_wrap.bmp
   ├─ PiplupOpenGL.vcxproj
   └─ PiplupOpenGL.vcxproj.filters
```

## 파일 설명

| 파일                                  | 설명                                        |
| ----------------------------------- | ----------------------------------------- |
| `main.cpp`                          | GLUT 초기화, 창 생성, 콜백 함수 등록                  |
| `App.h` / `App.cpp`                 | OpenGL 초기화, 조명, 카메라, 화면 출력, 키보드/마우스 입력 처리 |
| `Geometry.h` / `Geometry.cpp`       | 타원체, 텍스처 타원체, 박스 도형 함수 정의                 |
| `PiplupModel.h` / `PiplupModel.cpp` | 펭도리 캐릭터의 각 부위 모델링 및 조립                    |
| `Texture.h` / `Texture.cpp`         | Windows BMP 리소스를 OpenGL 텍스처로 변환           |
| `resource.h`                        | BMP 리소스 ID 정의                             |
| `PiplupOpenGL.rc`                   | `piplup_head_wrap.bmp` 리소스 등록             |
| `piplup_head_wrap.bmp`              | 머리 텍스처 이미지                                |
| `PiplupOpenGL.vcxproj`              | Visual Studio 프로젝트 설정                     |
| `PiplupOpenGL.vcxproj.filters`      | Visual Studio 솔루션 탐색기 파일 분류               |

## 실행 방법

1. Visual Studio 2022에서 `PiplupOpenGL.sln`을 연다.
2. 빌드 구성을 `Debug`, 플랫폼을 `x64`로 설정한다.
3. freeglut include/lib 경로와 `freeglut.lib` 연결 설정을 확인한다.
4. `빌드 → 솔루션 다시 빌드`를 실행한다.
5. `F5` 또는 `Ctrl + F5`로 실행한다.

## 조작법

| 조작            | 기능       |
| ------------- | -------- |
| 마우스 왼쪽 버튼 드래그 | 캐릭터 회전   |
| `A` / `a`     | Zoom-in  |
| `Z` / `z`     | Zoom-out |
| `ESC`         | 프로그램 종료  |

## freeglut 설정 참고

현재 프로젝트는 `#include <freeglut.h>`를 사용합니다.

Visual Studio 프로젝트 설정에는 다음 항목이 필요합니다.

| 설정 항목      | 내용                                          |
| ---------- | ------------------------------------------- |
| 포함 디렉터리    | `C:\freeglut\include\GL`                    |
| 라이브러리 디렉터리 | `C:\freeglut\lib\x64`                       |
| 추가 종속성     | `freeglut.lib`, `opengl32.lib`, `glu32.lib` |
| DLL        | x64용 `freeglut.dll` 필요                      |

## 텍스처 리소스

현재 텍스처 파일은 `piplup_head_wrap.bmp`입니다.

```rc
IDB_PIPLUP_HEAD BITMAP "piplup_head_wrap.bmp"
```

해당 리소스는 `Texture.cpp`에서 OpenGL 텍스처로 변환되어 머리 타원체에 적용됩니다.
