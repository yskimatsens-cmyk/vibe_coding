# O'Hara-Rudy ORd Model - Refactored Version

## 프로젝트 구조

### 파일 구성
- **main_refactored.cpp**: 메인 시뮬레이션 루프 및 전체 제어
- **currents.cpp/h**: 이온 전류 계산 (INa, IKr, IKs, ICaL 등)
- **calcium.cpp/h**: 칼슘 처리 및 플럭스 계산
- **constants.h**: 모든 물리 상수 및 파라미터
- **state.h**: 상태 변수 선언
- **CMakeLists.txt**: CMake 빌드 시스템
- **main.cpp**: 원본 코드 (레퍼런스)

## 코드 개선 사항

### 1. 모듈화
- 큰 RGC() 함수를 여러 소형 함수로 분리:
  - `compute_sodium_currents()`: INa, INaL
  - `compute_ito_current()`: Ito
  - `compute_calcium_currents()`: ICaL, ICaNa, ICaK
  - `compute_delayed_rectifier_currents()`: IKr, IKs
  - `compute_inward_rectifier_current()`: IK1
  - `compute_naca_exchanger()`: INaCa
  - `compute_nak_pump()`: INaK
  - `compute_background_currents()`: IKb, INab, ICab, IpCa

- 칼슘 처리를 별도 모듈로:
  - `compute_calcium_fluxes()`: Jrel, Jup, Jtr, Jleak
  - `update_ion_concentrations()`: 이온 농도 업데이트

### 2. 가독성 개선
- 각 함수별로 명확한 목적 정의
- 상세한 주석 추가
- 논리적 섹션 구분
- 전역 변수를 헤더 파일에서 선언

### 3. 코드 재사용성
- 각 기능이 독립적 함수로 구현
- 파라미터 변경 시 한 곳만 수정
- 테스트 및 디버깅이 용이

## 컴파일 방법

### 방법 1: CMake 사용 (권장)

```bash
# 빌드 디렉토리 생성
mkdir build
cd build

# CMake 실행
cmake ..

# 컴파일
cmake --build . --config Release

# 실행
./bin/ord_model        # Linux/Mac
./bin/Release/ord_model.exe   # Windows
```

### 방법 2: 직접 컴파일 (gcc/clang)

**Linux/Mac:**
```bash
g++ -O2 -o ord_model main_refactored.cpp currents.cpp calcium.cpp -lm
./ord_model
```

**Windows (PowerShell):**
```powershell
g++ -O2 -o ord_model.exe main_refactored.cpp currents.cpp calcium.cpp -lm
.\ord_model.exe
```

### 방법 3: Visual Studio (Windows)

```bash
# MSVC 컴파일러 사용
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019"
cmake --build . --config Release
Release\ord_model.exe
```

## 실행

```bash
./ord_model
```

결과는 `output.txt` 파일로 저장됩니다.

## 출력 파일 (output.txt)

다음 데이터를 탭으로 구분된 형식으로 저장합니다:
- 시간 (t)
- 막 전압 (v)
- 이온 농도 (nai, ki, cai 등)
- 전류 값 (INa, IKr, IKs 등)
- 칼슘 플럭스 (Jrel, Jup 등)
- 타임스텝 (dt)
- 활동전위 지속시간 (APD)

## 시뮬레이션 파라미터 수정

### constants.h에서 수정 가능한 항목:

**시뮬레이션 설정:**
```cpp
const double CL = 1000;        // 자극 주기 (ms)
const double ft = 1000 * CL;   // 총 시뮬레이션 시간 (ms)
const int skip = 10;           // 저장 간격 (매 10번째 스텝)
```

**자극 파라미터:**
```cpp
const double amp = -80;        // 자극 진폭 (µA/µF)
const double start = 0;        // 자극 시작시간 (ms)
const double duration = 0.5;   // 자극 지속시간 (ms)
```

**세포 종류:**
```cpp
const int celltype = 0;        // 0: 심내막, 1: 심외막, 2: M세포
```

## 성능 최적화 팁

1. **최적화 플래그 사용**: `-O2` 또는 `-O3` 사용
2. **출력 빈도 조정**: `skip` 값을 크게 (예: 100) 하면 파일 쓰기 오버헤드 감소
3. **시뮬레이션 시간 단축**: `ft` 값을 줄임 (예: 10000으로 설정)

## 문제 해결

### 컴파일 오류
- 모든 .cpp와 .h 파일이 같은 디렉토리에 있는지 확인
- C++ 표준이 C++11 이상인지 확인

### 런타임 오류
- `output.txt` 파일이 쓰기 가능한 위치에 있는지 확인
- 충분한 디스크 공간 확인 (큰 시뮬레이션은 수GB 필요 가능)

### 느린 실행 속도
- CMake의 Release 빌드 모드 사용
- 최적화 플래그 확인
- 시뮬레이션 파라미터 검토

## 원본 모델 참고

**원본 논문:**
O'Hara, T., Virag, L., Varro, A., & Rudy, Y. (2011).
"Simulation of the Undiseased Human Cardiac Ventricular Action Potential: 
Model Formulation and Experimental Validation"
PLoS Computational Biology, 7(8), e1002061.

**웹사이트:** http://rudylab.wustl.edu
**이메일:** tom.ohara@gmail.com / rudy@wustl.edu

## 라이선스

원본 코드의 BSD 라이선스를 따릅니다.
