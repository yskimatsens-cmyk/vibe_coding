# 🚀 빠른 시작 가이드 (5분)

## 📦 설치 (Linux/Mac)

```bash
# 1. 컴파일
g++ -O2 -o ord_model main_refactored.cpp currents.cpp calcium.cpp -lm

# 2. 실행
./ord_model

# 3. 결과 확인
ls -lh output.txt      # 파일 생성 확인
head output.txt        # 첫 줄 보기
```

## 📦 설치 (Windows PowerShell)

```powershell
# 1. 컴파일
g++ -O2 -o ord_model.exe main_refactored.cpp currents.cpp calcium.cpp -lm

# 2. 실행
.\ord_model.exe

# 3. 결과 확인
ls output.txt          # 파일 생성 확인
type output.txt | head # 첫 줄 보기
```

## 📊 결과 분석 (Python)

```python
import pandas as pd
import matplotlib.pyplot as plt

# 데이터 읽기
df = pd.read_csv('output.txt', sep='\t', comment='v')

# 전압 그래프
plt.figure(figsize=(12, 4))
plt.plot(df['t'], df['v'])
plt.xlabel('Time (ms)')
plt.ylabel('Voltage (mV)')
plt.title('Action Potential')
plt.grid()
plt.show()

# 이온 농도 그래프
fig, axes = plt.subplots(2, 2, figsize=(12, 8))
axes[0, 0].plot(df['t'], df['nai'])
axes[0, 0].set_title('Na+ (intracellular)')
axes[0, 1].plot(df['t'], df['ki'])
axes[0, 1].set_title('K+ (intracellular)')
axes[1, 0].plot(df['t'], df['cai'])
axes[1, 0].set_title('Ca2+ (cytoplasm)')
axes[1, 1].plot(df['t'], df['cajsr'])
axes[1, 1].set_title('Ca2+ (JSR)')
plt.tight_layout()
plt.show()

# 전류 분석
fig, axes = plt.subplots(2, 2, figsize=(12, 8))
axes[0, 0].plot(df['t'], df['INa'])
axes[0, 0].set_title('INa')
axes[0, 1].plot(df['t'], df['ICaL'])
axes[0, 1].set_title('ICaL')
axes[1, 0].plot(df['t'], df['IKr'] + df['IKs'])
axes[1, 0].set_title('IKr + IKs')
axes[1, 1].plot(df['t'], df['IK1'])
axes[1, 1].set_title('IK1')
plt.tight_layout()
plt.show()
```

## 🔧 파라미터 변경

### 더 긴 시뮬레이션
```cpp
// constants.h 수정
const double ft = 5000 * CL;  // 5000 비트 대신 1000

// 또는 단축
const double ft = 100 * CL;   // 100 비트 (빠른 테스트용)
```

### 더 강한 자극
```cpp
// constants.h 수정
const double amp = -120;  // 더 강한 자극
```

### 다른 세포 타입
```cpp
// constants.h 수정
const int celltype = 0;   // 심내막 (기본값)
const int celltype = 1;   // 심외막
const int celltype = 2;   // M 세포
```

## 📈 시뮬레이션 성능

| CPU | 시간 | 속도 |
|-----|------|------|
| Intel i7 | ~30초 | 빠름 |
| Intel i5 | ~60초 | 보통 |
| Intel i3 | ~120초 | 느림 |
| Raspberry Pi | ~600초 | 매우 느림 |

**팁**: 빠른 테스트를 위해 `ft = 1000`으로 설정하면 1초 내에 완료됩니다.

## 📊 출력 형식

`output.txt` 파일은 탭으로 구분된 CSV 형식:

```
t          v        nai   ... INa    ... APD
0.0        -87.5    7.0   ... 0.0    ... 0.0
0.01       -87.4    7.0   ... 0.1    ... 0.0
0.02       -87.3    7.0   ... 0.2    ... 0.0
...
```

### 주요 열 설명
- **t**: 시간 (ms)
- **v**: 막 전압 (mV)
- **nai, ki, cai**: 이온 농도 (mM)
- **INa, ICaL, IKr**: 전류 (µA/µF)
- **Jrel, Jup**: 칼슘 플럭스 (mM/ms)
- **APD**: 활동전위 지속시간 (ms)

## 🐛 문제 해결

### "command not found: g++"
```bash
# Mac: Xcode 설치
xcode-select --install

# Windows: MinGW 설치
# https://www.mingw-w64.org/

# Linux: gcc 설치
sudo apt-get install build-essential
```

### "Cannot open output.txt"
```bash
# 현재 디렉토리 확인
pwd          # Linux/Mac
cd           # Windows

# 쓰기 권한 확인
chmod 755 .  # Linux/Mac
```

### 실행 오류: "NaN 또는 Inf"
- 시뮬레이션 파라미터 확인 (상수가 0이 아닌가?)
- 파이널 시간이 충분히 긴가? (최소 CL 값)
- 초기 조건이 합리적인가?

## 🎓 학습 경로

### 1단계: 기본 이해 (10분)
- README.md 읽기
- 코드 구조 이해

### 2단계: 실행해보기 (5분)
- 컴파일 및 실행
- output.txt 결과 확인

### 3단계: 파라미터 변경 (10분)
- constants.h 수정
- 결과 비교

### 4단계: 코드 분석 (30분)
- currents.cpp의 각 함수 읽기
- 각 이온 채널의 역할 이해

### 5단계: 새 기능 추가 (1시간+)
- REFACTORING_GUIDE.md 읽기
- 새로운 함수 추가 시도

## 📚 추천 자료

### 심장 전기생리학
- Hodgkin-Huxley 모델 이해
- 이온 채널의 종류와 특성
- 활동전위의 단계

### 모델링 기초
- 미분방정식 수치 해석
- Euler 방법 vs Runge-Kutta
- 타임스텝 제어

### C++ 리팩토링
- REFACTORING_GUIDE.md의 "확장 방법" 섹션
- 모듈화의 장점과 원칙

## 💬 자주 묻는 질문

**Q: 시뮬레이션이 느립니다**
A: `constants.h`에서 `ft` 값을 줄이거나 `skip` 값을 크게 하세요.

**Q: 결과가 이상합니다**
A: 원본 코드(main.cpp)와 비교해보세요. 같아야 합니다.

**Q: 어떤 선포체에서 시작해야 하나요?**
A: `constants.h`를 읽고, 파라미터의 의미를 이해한 후, `main_refactored.cpp`의 `perform_timestep()` 함수를 보세요.

## 🎯 다음 할 일

- [ ] 코드 컴파일 및 실행
- [ ] output.txt 생성 확인
- [ ] Python으로 그래프 그려보기
- [ ] 파라미터 하나 변경해보기
- [ ] 결과 분석해보기
- [ ] README.md의 "시뮬레이션 파라미터 수정" 섹션 읽기
- [ ] REFACTORING_GUIDE.md 읽기
- [ ] 코드의 한 함수 (예: `compute_sodium_currents()`) 상세히 분석

---

**이제 시작할 준비가 되었습니다!** 🚀

질문이 있으면 코드의 주석을 읽거나 README.md를 참조하세요.
