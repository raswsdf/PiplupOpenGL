# PiplupOpenGL

OpenGL/freeglut 기반 3D 펭도리(Piplup) 캐릭터 모델링 프로젝트
컴퓨터 그래픽스 프로젝트 명세에 맞추어 OpenGL primitive와 간단한 수학적 변형 도형을 사용해 3D 캐릭터를 구성

## 1. 과제 명세 요약

본 과제는 OpenGL primitive 모델링 함수와 간단히 모델링 가능한 메쉬를 이용해 3D 캐릭터를 모델링하는 프로젝트이다.
모델링 요소는 모두 3D 객체여야 하며, 2D 그림만으로 표현하면 안 된다. 
각 요소는 원점 기준 좌표계에서 만든 뒤 `glTranslatef`, `glRotatef`, `glScalef` 등을 이용해 원하는 위치에 배치해야 하고, 마우스 드래그를 이용한 3D rotation이 구현되어야 한다.
키보드 `a`를 이용한 zoom-in과 `z`를 이용한 zoom-out이 구현되어야 하고, texture file은 자유롭게 사용할 수 있다.
단, 미리 제작된 mesh 파일을 읽어오는 방식은 허용되지 않는다. 

<제출 시 Visual Studio 프로젝트 파일, `.cpp`, `.h`, 함수 설명 및 실행 사례 PPT, 실행 영상을 함께 제출 필요>

## 2. 개발 환경 및 구축 생태계

| 항목         | 내용                                         |
| ---------- | ------------------------------------------ |
| OS         | Windows                                    |
| IDE        | Visual Studio 2022                         |
| 개발 언어      | C++                                        |
| 그래픽스 라이브러리 | OpenGL                                     |
| 윈도우/입력 처리  | freeglut                                   |
| 프로젝트 구성    | Debug / x64                                |
| 프로젝트 이름    | `PiplupOpenGL`                             |
| 텍스처 파일     | `piplup_face.bmp`                          |
| 리소스 방식     | `.rc` 파일과 `resource.h`를 이용한 Windows 리소스 등록 |

OpenGL 실행을 위해 freeglut을 사용하며, 교수님 설치 자료의 방식에 따라 include 경로, library 경로, 추가 종속성, DLL 배치가 필요.

현재 코드는 `#include <freeglut.h>`를 사용하며, `main.cpp`에서 `glutInit()`을 호출한 뒤 GLUT 창과 콜백 함수를 등록.

텍스처는 `piplup_face.bmp`를 Windows 리소스로 등록한 뒤 `Texture.cpp`에서 OpenGL 텍스처로 변환해 사용.

## 3. freeglut 설정 요약

freeglut을 설치한 뒤 Visual Studio 프로젝트 속성

| 설정 항목      | 내용                                 |
| ---------- | ---------------------------------- |
| 포함 디렉터리    | freeglut의 include 경로 추가            |
| 라이브러리 디렉터리 | x64 사용 시 freeglut의 x64 lib 경로 추가   |
| 추가 종속성     | `freeglut.lib` 추가                  |
| DLL 파일     | x64용 `freeglut.dll`을 실행 가능한 위치에 배치 |

(x64 환경에서 실행하므로 freeglut도 x64 기준으로 설정 필요)

## 4. 파일 구성

```text
PiplupOpenGL/
├─ README.md
├─ .gitignore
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
   ├─ piplup_face.bmp
   ├─ PiplupOpenGL.vcxproj
   └─ PiplupOpenGL.vcxproj.filters
```

| 파일                                  | 설명                                                 |
| ----------------------------------- | -------------------------------------------------- |
| `main.cpp`                          | 프로그램 시작점. GLUT 초기화, 창 생성, 콜백 함수 등록을 담당.      |
| `App.h` / `App.cpp`                 | OpenGL 초기화, 화면 출력, 조명, 카메라, 키보드 입력, 마우스 입력을 담당. |
| `Geometry.h` / `Geometry.cpp`       | 타원체, 박스 등 반복적으로 사용하는 기본 3D 도형 함수를 정의.           |
| `PiplupModel.h` / `PiplupModel.cpp` | 펭도리의 머리, 몸통, 얼굴, 눈, 부리, 날개, 발, 꼬리 등을 조립.        |
| `Texture.h` / `Texture.cpp`         | BMP 리소스를 OpenGL 텍스처로 변환.                        |
| `resource.h`                        | 텍스처 리소스 ID를 정의.                                 |
| `PiplupOpenGL.rc`                   | `piplup_face.bmp`를 프로젝트 리소스로 등록.                |
| `piplup_face.bmp`                   | 펭도리 얼굴에 사용되는 BMP 텍스처 파일.                        |
| `PiplupOpenGL.vcxproj`              | Visual Studio 프로젝트 설정 파일.                       |
| `PiplupOpenGL.vcxproj.filters`      | Visual Studio 솔루션 탐색기 파일 분류 정보.                 |

## 5. 실행 방법

1. Visual Studio 2022에서 `PiplupOpenGL.sln`을 열고
2. 구성을 `Debug`, 플랫폼을 `x64`로 설정
3. freeglut 경로와 라이브러리 설정을 확인
4. `빌드 → 솔루션 다시 빌드`를 실행
5. `F5` 또는 `Ctrl + F5`로 실행

## 6. 조작법

| 조작            | 기능        |
| ------------- | --------- |
| 마우스 왼쪽 버튼 드래그 | 캐릭터 3D 회전 |
| `a` 또는 `A`    | Zoom-in   |
| `z` 또는 `Z`    | Zoom-out  |
| `ESC`         | 프로그램 종료   |

## 7. 수정 필요 사항

* (코드 수정 꼭 필요한 부분)
* 바닥 오브젝트 추가 필요(0601) - 바닥은 얇은 3D 객체로 구현해야 하는 걸까
* 펭도리의 망토 / 꼬리 제작 필요(0601) - 시간이 없어 못 만듦
* 
* (코드 수정 고민 중)
* 얼굴 bmp 대신 머리 bmp 전체로 덧씌울지 고민 중(0601)- bmp 재제작해야 해서 시간이 걸릴 듯
* 부리 모양이 비슷하지 않아서 고민 중(0601)
* 
* 꼬일까봐 `.vs`, `x64`, `Debug`, `Release`, `.git` 같은 빌드/환경 파일은 제외하고 올림
* 
* 현재 텍스처 로딩 방식은 Windows 리소스 기반

![Piplup 실행 화면](./0601.png)