# 🏥 ECG 모니터링 웹 사이트 구축 설계 문서

**문서 버전**: 1.0  
**작성일**: 2026년 1월 16일  
**문서 상태**: 최종 설계 단계  
**목표 대상**: 의료 기관 및 텔레메디신 플랫폼

---

## 📑 목차

1. [프로젝트 개요](#프로젝트-개요)
2. [시스템 요구사항](#시스템-요구사항)
3. [아키텍처 설계](#아키텍처-설계)
4. [데이터베이스 설계](#데이터베이스-설계)
5. [API 명세](#api-명세)
6. [UI/UX 설계](#uiux-설계)
7. [보안 및 규정 준수](#보안-및-규정-준수)
8. [성능 및 확장성](#성능-및-확장성)
9. [배포 및 인프라](#배포-및-인프라)
10. [개발 일정](#개발-일정)
11. [예산 및 리소스](#예산-및-리소스)

---

## 1. 프로젝트 개요

### 1.1 프로젝트 목표

**ECG 모니터링 웹 사이트**는 다음을 지원하는 클라우드 기반 의료 모니터링 플랫폼입니다:
- ✅ 실시간 12-lead ECG 신호 수집 및 분석
- ✅ 다중 환자 동시 모니터링 (100명 이상)
- ✅ 의료진을 위한 대시보드 및 경보 시스템
- ✅ 환자 기록 관리 및 의료 데이터 분석
- ✅ 모바일 기기 대응

### 1.2 핵심 기능

| 기능 | 설명 | 우선순위 |
|------|------|---------|
| **실시간 ECG 수집** | 생리신호 모니터 연동 | P0 (필수) |
| **다중 환자 대시보드** | 12명 이상 동시 모니터링 | P0 (필수) |
| **자동 이상 감지** | AI 기반 부정맥 탐지 | P0 (필수) |
| **경보 시스템** | 임계값 기반 알람 | P0 (필수) |
| **의료 기록** | DICOM, HL7 지원 | P1 (높음) |
| **통계 분석** | 시계열 분석, 보고서 생성 | P1 (높음) |
| **모바일 앱** | iOS/Android 대응 | P2 (중간) |
| **텔레메디신** | 원격 진료 기능 | P2 (중간) |

### 1.3 성공 기준

- 운영 가용성: 99.9% (SLA)
- 데이터 처리 지연: < 100ms
- 동시 사용자: 1,000명 이상
- HIPAA 준수율: 100%
- 데이터 손실률: 0%

---

## 2. 시스템 요구사항

### 2.1 기능 요구사항 (FR)

#### 2.1.1 환자 관리
- FR-001: 환자 정보 등록/수정/삭제
- FR-002: 환자 의료 기록 저장 (DICOM, ECG 데이터)
- FR-003: 환자 검색 (ID, 이름, 의료 번호)
- FR-004: 환자 그룹 관리 (병동, 과)
- FR-005: 환자 접근 권한 제어

#### 2.1.2 ECG 모니터링
- FR-010: 실시간 ECG 신호 수집 (500 Hz 샘플링)
- FR-011: 12-lead ECG 디스플레이
- FR-012: ECG 파형 확대/축소
- FR-013: ECG 기록 저장 (최소 72시간)
- FR-014: ECG 재생 및 분석

#### 2.1.3 신호 분석
- FR-020: 심박수(HR) 계산
- FR-021: 부정맥 탐지 (QRS 감지)
- FR-022: ST 변화 모니터링
- FR-023: T파 이상 감지
- FR-024: PR 간격 분석

#### 2.1.4 경보 시스템
- FR-030: 임계값 설정 가능한 경보
- FR-031: 다단계 경보 (정보, 경고, 긴급)
- FR-032: 경보 음성 및 시각 신호
- FR-033: 경보 이력 저장
- FR-034: 경보 확인 및 표시 기능

#### 2.1.5 대시보드
- FR-040: 실시간 다중 환자 모니터링 (3x4 그리드)
- FR-041: 환자별 Vital Signs 표시
- FR-042: 시스템 상태 표시
- FR-043: 경보 현황 표시
- FR-044: 대시보드 커스터마이징

#### 2.1.6 보고 및 분석
- FR-050: 자동 보고서 생성 (PDF)
- FR-051: 심박 변이도(HRV) 분석
- FR-052: 통계 자료 생성
- FR-053: 추세 분석 그래프
- FR-054: 데이터 내보내기 (CSV, XML)

### 2.2 비기능 요구사항 (NFR)

#### 2.2.1 성능
- NFR-001: 응답 시간 < 200ms (95th percentile)
- NFR-002: 처리량: 10,000 ECG 데이터 포인트/초
- NFR-003: 데이터 처리 지연: < 100ms
- NFR-004: 페이지 로드: < 3초
- NFR-005: 동시 사용자: 1,000명

#### 2.2.2 신뢰성
- NFR-010: 시스템 가용성: 99.9%
- NFR-011: 데이터 무결성: 100%
- NFR-012: 복구 시간(RTO): 1시간
- NFR-013: 복구 지점(RPO): 5분
- NFR-014: 중복도: 3배 (최소 2 복사본)

#### 2.2.3 보안
- NFR-020: 암호화: AES-256 (저장), TLS 1.3 (전송)
- NFR-021: 인증: OAuth 2.0 + MFA
- NFR-022: 감사: 모든 접근 로깅
- NFR-023: HIPAA 준수: 100%
- NFR-024: 취약점 스캔: 월 1회 이상

#### 2.2.4 확장성
- NFR-030: 환자 수: 10,000명 (향후 100,000명)
- NFR-031: 데이터 저장: 1PB 이상
- NFR-032: 부하 분산: 자동 스케일링
- NFR-033: 멀티테넌트 지원

#### 2.2.5 사용성
- NFR-040: 사용자 만족도: > 4.5/5.0
- NFR-041: 교육 시간: 4시간 이내
- NFR-042: 접근성: WCAG 2.1 AA 준수

---

## 3. 아키텍처 설계

### 3.1 전체 시스템 아키텍처

```
┌─────────────────────────────────────────────────────────────┐
│                     Client Layer (UI/UX)                     │
├──────────────────────┬─────────────────┬──────────────────┤
│  Web Browser         │  Mobile App     │  Medical Device  │
│  (React/Vue.js)      │  (Flutter)      │  Integration     │
└──────────────────────┴─────────────────┴──────────────────┘
                           ↓ (REST/WebSocket)
┌─────────────────────────────────────────────────────────────┐
│              API Gateway & Load Balancer (Nginx)             │
│        Rate Limiting | Authentication | Routing             │
└─────────────────────────────────────────────────────────────┘
                           ↓
┌─────────────────────────────────────────────────────────────┐
│              Microservices Layer (Kubernetes)                │
├──────────────────┬──────────────────┬──────────────────────┤
│ User Service     │ Patient Service  │ ECG Signal Service  │
│ • Auth           │ • Profile        │ • Collection        │
│ • Authorization  │ • Medical Hist   │ • Processing        │
│ • Role Mgmt      │ • Demographics   │ • Storage           │
├──────────────────┼──────────────────┼──────────────────────┤
│ Monitoring Service    │ Analytics Service    │ Alert Service  │
│ • Real-time Dash     │ • Data Analysis      │ • Notification │
│ • Multi-patient View │ • Report Generation  │ • Escalation   │
│ • Status Tracking    │ • Statistics         │ • Audit Log    │
└──────────────────┴──────────────────┴──────────────────────┘
                           ↓
┌─────────────────────────────────────────────────────────────┐
│           Message Queue (Kafka/RabbitMQ)                     │
│    Event Streaming | Async Processing | Data Replication   │
└─────────────────────────────────────────────────────────────┘
                           ↓
┌─────────────────────────────────────────────────────────────┐
│            Data Layer (Storage & Database)                   │
├──────────────────┬──────────────────┬──────────────────────┤
│ SQL Database     │ Time Series DB   │ NoSQL Database      │
│ (PostgreSQL)     │ (InfluxDB)       │ (MongoDB)           │
│ • Patients       │ • ECG Data       │ • Logs              │
│ • Users          │ • Vital Signs    │ • Cache             │
│ • Records        │ • Metrics        │ • Sessions          │
├──────────────────┼──────────────────┼──────────────────────┤
│ File Storage (S3)         │ Search Engine (Elasticsearch)     │
│ • DICOM Files             │ • Full-text Search                │
│ • Medical Images          │ • Data Indexing                   │
│ • Backup Archives         │ • Analytics                       │
└──────────────────┴──────────────────┴──────────────────────┘
```

### 3.2 기술 스택

#### Frontend
- **프레임워크**: React 18 + TypeScript
- **상태 관리**: Redux Toolkit
- **UI 라이브러리**: Material-UI v5 + Tailwind CSS
- **실시간 통신**: Socket.IO
- **차트**: Chart.js + Plotly.js
- **번들러**: Webpack/Vite

#### Backend
- **언어**: Python 3.11 + FastAPI
- **웹 서버**: Uvicorn
- **실시간 처리**: Apache Flink
- **신호 처리**: NumPy + SciPy + OpenCV
- **ML/AI**: TensorFlow + scikit-learn
- **기본 제어**: Django ORM

#### Database
- **관계형**: PostgreSQL 15 (주 DB)
- **시계열**: InfluxDB 2.x (ECG 데이터)
- **캐시**: Redis 7.x
- **검색**: Elasticsearch 8.x
- **파일 저장**: MinIO (S3 compatible)

#### Infrastructure
- **컨테이너**: Docker
- **오케스트레이션**: Kubernetes (EKS/GKE)
- **모니터링**: Prometheus + Grafana
- **로깅**: ELK Stack (Elasticsearch + Logstash + Kibana)
- **CI/CD**: GitHub Actions + ArgoCD
- **클라우드**: AWS / GCP / Azure

### 3.3 서비스 간 통신

```
동기 통신 (REST/gRPC):
- Client ↔ API Gateway
- API Gateway ↔ Services
- Service-to-Service 호출

비동기 통신 (Event-Driven):
- ECG Service → Kafka
- Analytics Service ← Kafka
- Alert Service ← Kafka
```

---

## 4. 데이터베이스 설계

### 4.1 관계형 데이터베이스 (PostgreSQL)

#### users 테이블
```sql
CREATE TABLE users (
    id UUID PRIMARY KEY,
    username VARCHAR(50) UNIQUE NOT NULL,
    email VARCHAR(100) UNIQUE NOT NULL,
    password_hash VARCHAR(255) NOT NULL,
    first_name VARCHAR(100),
    last_name VARCHAR(100),
    role VARCHAR(50) NOT NULL, -- admin, doctor, nurse, technician
    department VARCHAR(100),
    license_number VARCHAR(100),
    is_active BOOLEAN DEFAULT true,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    last_login TIMESTAMP
);
```

#### patients 테이블
```sql
CREATE TABLE patients (
    id UUID PRIMARY KEY,
    medical_id VARCHAR(50) UNIQUE NOT NULL,
    first_name VARCHAR(100) NOT NULL,
    last_name VARCHAR(100) NOT NULL,
    date_of_birth DATE NOT NULL,
    gender VARCHAR(10),
    blood_type VARCHAR(10),
    allergies TEXT,
    medications TEXT,
    comorbidities TEXT,
    emergency_contact VARCHAR(100),
    phone_number VARCHAR(20),
    address TEXT,
    hospital_admission_date TIMESTAMP,
    hospital_discharge_date TIMESTAMP,
    ward VARCHAR(100),
    bed_number VARCHAR(20),
    attending_physician_id UUID REFERENCES users(id),
    is_monitored BOOLEAN DEFAULT true,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);
```

#### ecg_sessions 테이블
```sql
CREATE TABLE ecg_sessions (
    id UUID PRIMARY KEY,
    patient_id UUID REFERENCES patients(id) NOT NULL,
    start_time TIMESTAMP NOT NULL,
    end_time TIMESTAMP,
    device_id VARCHAR(100),
    sampling_rate INTEGER DEFAULT 500, -- Hz
    leads INTEGER DEFAULT 12,
    is_complete BOOLEAN DEFAULT false,
    notes TEXT,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);
```

#### alarms 테이블
```sql
CREATE TABLE alarms (
    id UUID PRIMARY KEY,
    patient_id UUID REFERENCES patients(id) NOT NULL,
    alarm_type VARCHAR(50), -- tachycardia, bradycardia, arrhythmia, etc.
    severity VARCHAR(20), -- info, warning, critical
    description TEXT,
    threshold_value FLOAT,
    actual_value FLOAT,
    is_acknowledged BOOLEAN DEFAULT false,
    acknowledged_by UUID REFERENCES users(id),
    acknowledged_at TIMESTAMP,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    resolved_at TIMESTAMP,
    INDEX idx_patient_created (patient_id, created_at),
    INDEX idx_severity (severity)
);
```

### 4.2 시계열 데이터베이스 (InfluxDB)

#### ECG 데이터 저장
```
Measurement: ecg_signal
Tags:
  - patient_id
  - lead_number (I, II, III, aVR, aVL, aVF, V1-V6)
  - session_id
  - device_id

Fields:
  - voltage (Float) - mV 단위
  - heart_rate (Int) - bpm
  - qrs_detected (Bool)
  - artifact_detected (Bool)

Example:
ecg_signal,patient_id=001,lead=II,session_id=abc123 voltage=0.45,heart_rate=72,qrs_detected=true 1642345678000000000
```

#### Vital Signs 데이터
```
Measurement: vital_signs
Tags:
  - patient_id
  - monitor_id

Fields:
  - heart_rate (Int) - bpm
  - blood_pressure_systolic (Int)
  - blood_pressure_diastolic (Int)
  - oxygen_saturation (Float) - %
  - respiratory_rate (Int) - bpm
  - temperature (Float) - °C
```

### 4.3 인덱싱 전략

```sql
-- PostgreSQL 인덱스
CREATE INDEX idx_patient_created ON alarms(patient_id, created_at DESC);
CREATE INDEX idx_patient_acknowledged ON alarms(patient_id, is_acknowledged);
CREATE INDEX idx_ecg_sessions_patient ON ecg_sessions(patient_id, start_time DESC);
CREATE UNIQUE INDEX idx_user_email ON users(email);

-- InfluxDB 태그 인덱싱 (자동)
-- 태그는 모두 인덱싱됨
```

---

## 5. API 명세

### 5.1 REST API 엔드포인트

#### 환자 관리 API

```
GET    /api/v1/patients                    # 환자 목록 조회
POST   /api/v1/patients                    # 새 환자 등록
GET    /api/v1/patients/{patient_id}       # 환자 상세 정보
PUT    /api/v1/patients/{patient_id}       # 환자 정보 수정
DELETE /api/v1/patients/{patient_id}       # 환자 정보 삭제

GET    /api/v1/patients/{patient_id}/history    # 의료 기록
GET    /api/v1/patients/{patient_id}/medications # 복용약
GET    /api/v1/patients/{patient_id}/alerts     # 경보 이력
```

#### ECG 데이터 API

```
GET    /api/v1/ecg/sessions                     # ECG 세션 목록
POST   /api/v1/ecg/sessions                     # 새 세션 시작
GET    /api/v1/ecg/sessions/{session_id}        # 세션 정보
GET    /api/v1/ecg/data/{session_id}            # 원본 ECG 데이터
POST   /api/v1/ecg/data                         # ECG 데이터 업로드
GET    /api/v1/ecg/analysis/{session_id}        # 분석 결과
```

#### 경보 API

```
GET    /api/v1/alerts                      # 현재 경보 목록
GET    /api/v1/alerts/active               # 미확인 경보
POST   /api/v1/alerts/{alarm_id}/acknowledge  # 경보 확인
GET    /api/v1/alerts/history              # 경보 이력
POST   /api/v1/alerts/rules                # 경보 규칙 설정
```

#### 분석 API

```
GET    /api/v1/analytics/dashboard         # 대시보드 요약
GET    /api/v1/analytics/hrv/{patient_id}  # 심박 변이도
GET    /api/v1/analytics/trends/{patient_id} # 추세 분석
POST   /api/v1/analytics/report            # 보고서 생성
GET    /api/v1/analytics/report/{report_id}  # 보고서 다운로드
```

### 5.2 WebSocket 이벤트

```
연결:
ws://api.example.com/ws/monitoring/{user_id}

클라이언트 → 서버:
{
  "action": "subscribe",
  "patient_id": "001",
  "event_types": ["ecg", "vital_signs", "alerts"]
}

서버 → 클라이언트 (실시간):
{
  "type": "ecg_data",
  "patient_id": "001",
  "lead": "II",
  "timestamp": 1642345678123,
  "voltage": 0.45,
  "heart_rate": 72
}

{
  "type": "alert",
  "patient_id": "001",
  "severity": "critical",
  "message": "Ventricular tachycardia detected"
}
```

### 5.3 요청/응답 형식

#### 성공 응답 (200 OK)
```json
{
  "success": true,
  "data": {
    "patient_id": "001",
    "name": "John Doe",
    "status": "monitoring"
  },
  "timestamp": "2026-01-16T10:30:00Z"
}
```

#### 에러 응답 (4xx, 5xx)
```json
{
  "success": false,
  "error": {
    "code": "PATIENT_NOT_FOUND",
    "message": "환자를 찾을 수 없습니다",
    "details": {
      "patient_id": "999"
    }
  },
  "timestamp": "2026-01-16T10:30:00Z"
}
```

---

## 6. UI/UX 설계

### 6.1 페이지 맵

```
Main Dashboard
├── Overview
│   ├── 12-Patient Monitor View (3x4 Grid)
│   ├── System Status
│   └── Active Alerts
├── Patient Management
│   ├── Patient List
│   ├── Patient Details
│   ├── Medical History
│   └── Admissions/Discharges
├── ECG Analysis
│   ├── Real-time ECG Display
│   ├── Multi-lead View
│   ├── Historical Data
│   └── Analysis Report
├── Alerts & Alarms
│   ├── Active Alerts
│   ├── Alert History
│   ├── Alert Configuration
│   └── Escalation Rules
├── Analytics
│   ├── HRV Analysis
│   ├── Trend Analysis
│   ├── Statistics
│   └── Report Generator
├── Administration
│   ├── User Management
│   ├── Department Management
│   ├── System Settings
│   └── Audit Logs
└── Settings
    ├── Profile
    ├── Preferences
    └── Logout
```

### 6.2 핵심 UI 컴포넌트

#### 1. 실시간 ECG 모니터 
- 12-lead 동시 표시
- 확대/축소 기능
- 그리드 레퍼런스
- 신호 품질 지표

#### 2. Vital Signs 패널
- 심박수(HR)
- 혈압(BP)
- 산소포화도(SpO₂)
- 호흡수(RR)
- 체온(Temp)

#### 3. 경보 표시
- 중증도별 색상 (정보/경고/긴급)
- 사운드 알림
- 진동 알림
- 자동 확인 옵션

#### 4. 다중 환자 대시보드
```
┌─────────────────────────────────────────┐
│ System Status | Time | Active Alarms    │
├─────────────────────────────────────────┤
│ ┌─────┐ ┌─────┐ ┌─────┐ ┌─────┐        │
│ │ P01 │ │ P02 │ │ P03 │ │ P04 │        │
│ │ ECG │ │ ECG │ │ ECG │ │ ECG │        │
│ │ 72  │ │ 88  │ │142  │ │ 70  │        │
│ └─────┘ └─────┘ └─────┘ └─────┘        │
│ ┌─────┐ ┌─────┐ ┌─────┐ ┌─────┐        │
│ │ P05 │ │ P06 │ │ P07 │ │ P08 │        │
│ │ ECG │ │ ECG │ │ ECG │ │ ECG │        │
│ │ 75  │ │ 82  │ │ 79  │ │ 94  │        │
│ └─────┘ └─────┘ └─────┘ └─────┘        │
│ ┌─────┐ ┌─────┐ ┌─────┐ ┌─────┐        │
│ │ P09 │ │ P10 │ │ P11 │ │ P12 │        │
│ │ ECG │ │ ECG │ │ ECG │ │ ECG │        │
│ │ 71  │ │ 75  │ │ 80  │ │ 77  │        │
│ └─────┘ └─────┘ └─────┘ └─────┘        │
└─────────────────────────────────────────┘
```

### 6.3 반응형 디자인

| 디바이스 | 해상도 | 레이아웃 | 우선순위 |
|---------|--------|---------|---------|
| 데스크톱 | ≥1920px | 3x4 그리드 (12명) | P0 |
| 태블릿 | 1280-1920px | 2x2 또는 2x3 그리드 | P1 |
| 모바일 | <1280px | 1열 (스크롤) | P2 |

### 6.4 접근성 (WCAG 2.1 AA)

- 색상 대비: WCAG AA 기준 이상
- 키보드 네비게이션: 모든 기능 지원
- 스크린 리더: ARIA 라벨 추가
- 글꼴: 최소 12px, 가독성 좋은 폰트

---

## 7. 보안 및 규정 준수

### 7.1 HIPAA 준수

#### 관리 보안
- 접근 제어: 역할 기반(RBAC)
- 감사 로깅: 모든 접근 기록
- 직원 교육: 연 1회 이상
- 보안 정책: 수립 및 시행

#### 물리적 보안
- 데이터 센터 보안
- 백업 시설 분리
- 네트워크 격리

#### 기술적 보안
- 암호화: AES-256 (저장), TLS 1.3 (전송)
- 접근 제어: MFA 필수
- 감시: 침입 감지 시스템
- 백업: 3중 복제

### 7.2 데이터 보안

```
Data Flow:
Medical Device → TLS 1.3 → API Gateway → IPSec VPN → Data Center
                 (암호화)    (인증)      (격리)     (암호화)

Data at Rest:
PostgreSQL: AES-256 (전체 디스크 암호화)
InfluxDB: AES-256
File Storage: AES-256
```

### 7.3 인증 및 인가

#### 인증 (Authentication)
```
1차 인증: 사용자명/비밀번호 (PBKDF2)
2차 인증(MFA): 
  - TOTP (Time-based One-Time Password)
  - SMS OTP
  - 보안 키(FIDO2)
```

#### 인가 (Authorization)
```
Role-Based Access Control (RBAC):
- Admin: 모든 기능 접근
- Doctor: 환자 조회, ECG 분석, 보고서
- Nurse: 환자 모니터링, 경보 확인
- Technician: 기기 관리, 데이터 입력
- Patient: 자신의 데이터만 조회
```

### 7.4 감사 및 모니터링

#### 감시 로그 항목
```
- 사용자 로그인/로그아웃
- 데이터 접근 (조회, 수정, 삭제)
- 경보 생성/확인
- 시스템 변경
- 보안 이벤트
```

#### 모니터링
- 실시간 침입 감지
- 이상 탐지 (ML)
- 일일 보안 스캔

---

## 8. 성능 및 확장성

### 8.1 성능 최적화

#### 캐싱 전략
```
Redis 캐시 계층:
- 환자 정보: TTL 1시간
- 알림 규칙: TTL 6시간
- 분석 결과: TTL 30분
- 세션: TTL 24시간
```

#### 데이터베이스 최적화
```
- 쿼리 최적화: 실행 계획 분석
- 인덱스: 자동 유지보수
- 파티셔닝: 월별 (시계열 데이터)
- 읽기 복제: 3개 이상의 복제본
```

#### 프론트엔드 최적화
```
- 코드 스플리팅: Route 기반
- 이미지 압축: WebP + 반응형
- 번들 크기: < 500KB (gzip)
- 캐싱: Service Worker
```

### 8.2 확장성

#### 수평 확장 (Horizontal Scaling)
```
Kubernetes Deployment:
- Pod 자동 확장: CPU > 80% 시 추가
- 최대 Pod: 100개
- 로드 밸런싱: Round-robin
- Circuit Breaker: 자동 격리
```

#### 데이터 확장
```
Database Sharding:
- 환자 ID 기준 샤드 (0-9, A-Z)
- 각 샤드는 독립적 인스턴스
- 총 용량: 1PB+
```

### 8.3 모니터링 지표

```
Application Metrics:
- 요청 처리 시간 (P50, P95, P99)
- 에러율
- 처리량 (RPS)
- 동시 연결 수

Infrastructure Metrics:
- CPU 사용률
- 메모리 사용률
- 디스크 I/O
- 네트워크 대역폭

Business Metrics:
- 활성 환자 수
- 경보 발생률
- 시스템 가용성
- 사용자 만족도
```

---

## 9. 배포 및 인프라

### 9.1 배포 아키텍처

```
┌─────────────────────────────────────────┐
│ Git Repository (GitHub)                 │
│ Main Branch ← Pull Request              │
└──────────────────┬──────────────────────┘
                   ↓ (Webhook)
┌──────────────────────────────────────────┐
│ CI/CD Pipeline (GitHub Actions)          │
│ • Build & Test                           │
│ • Security Scan (SAST)                   │
│ • Docker Image Build                     │
│ • Registry Push (ECR)                    │
└──────────────────┬───────────────────────┘
                   ↓
┌──────────────────────────────────────────┐
│ Staging Environment (AWS EKS)            │
│ • Integration Test                       │
│ • Performance Test                       │
│ • Security Test (DAST)                   │
└──────────────────┬───────────────────────┘
                   ↓ (Approval Gate)
┌──────────────────────────────────────────┐
│ Production Environment (AWS EKS)         │
│ • Blue-Green Deployment                  │
│ • Canary Release (5% → 25% → 100%)       │
│ • Health Check & Auto-Rollback           │
└──────────────────────────────────────────┘
```

### 9.2 인프라 요구사항

#### 계산 (Compute)
```
Development:
- 2x t3.medium (개발)
- 1x t3.small (데이터베이스)
총 비용: ~$100/월

Staging:
- 4x t3.large (앱)
- 2x t3.large (DB)
- 1x t3.medium (캐시)
총 비용: ~$500/월

Production:
- 20x t3.xlarge (앱)
- 5x r6g.2xlarge (DB)
- 3x r6g.large (캐시)
- Auto-scaling: 20-100 pods
총 비용: ~$10,000/월
```

#### 저장소 (Storage)
```
Production Requirements:
- 관계형 DB: 1TB
- 시계열 DB: 2TB
- 파일 저장소: 5TB
- 백업: 10TB (3중)
총 저장소: 18TB

Monthly Growth:
- ECG 데이터: 100GB
- 메타데이터: 10GB
```

### 9.3 고가용성 구성

```
┌─────────────────────────────────┐
│ CDN (CloudFront)                │ ← 정적 컨텐츠
└──────────────┬──────────────────┘
               ↓
┌─────────────────────────────────┐
│ API Gateway (Application Load   │
│ Balancer) - Multi-AZ            │
└──────────────┬──────────────────┘
               ↓
┌─────────────────────────────────┐
│ Kubernetes Cluster              │
│ • 3 Availability Zones          │
│ • 20+ Worker Nodes              │
│ • Pod Disruption Budget         │
└──────────────┬──────────────────┘
               ↓
┌─────────────────────────────────┐
│ Database (RDS Multi-AZ)         │
│ • Primary + Standby             │
│ • Auto-failover                 │
│ • Read replicas (3)             │
└─────────────────────────────────┘
```

---

## 10. 개발 일정

### 10.1 전체 프로젝트 타임라인

| 단계 | 기간 | 주요 활동 | 산출물 |
|------|------|---------|--------|
| **Kickoff** | 1주 | 팀 구성, 환경 설정 | 개발 환경 |
| **설계** | 3주 | 아키텍처, DB, API 설계 | 상세 설계서 |
| **개발 1차** | 8주 | 핵심 기능 (환자 관리, ECG 수집) | MVP |
| **테스트 1차** | 2주 | 단위/통합/시스템 테스트 | 테스트 리포트 |
| **개발 2차** | 6주 | 분석, 경보, 보고서 기능 | 완성된 애플리케이션 |
| **테스트 2차** | 2주 | 성능/보안/HIPAA 테스트 | 규정 준수 인증 |
| **UAT** | 3주 | 사용자 승인 테스트 | 승인 서명 |
| **배포** | 2주 | 프로덕션 배포, 교육 | 운영 시작 |
| **안정화** | 4주 | 모니터링, 버그 픽스 | 안정 버전 |
| **총 기간** | **31주** | - | - |

### 10.2 마이크로스프린트 계획

#### Sprint 1-2: 환자 관리 (2주)
- [ ] 환자 등록/수정/삭제
- [ ] 의료 기록 저장
- [ ] 권한 관리

#### Sprint 3-4: ECG 데이터 수집 (2주)
- [ ] 기기 연동 (SDK)
- [ ] 데이터 저장 (InfluxDB)
- [ ] 신호 검증

#### Sprint 5-6: 실시간 모니터링 (2주)
- [ ] 다중 환자 대시보드
- [ ] WebSocket 실시간 전송
- [ ] UI 컴포넌트

#### Sprint 7-8: 신호 분석 (2주)
- [ ] QRS 감지
- [ ] 심박수 계산
- [ ] 부정맥 탐지

#### Sprint 9-10: 경보 시스템 (2주)
- [ ] 임계값 설정
- [ ] 알람 생성/확인
- [ ] 이스칼레이션

---

## 11. 예산 및 리소스

### 11.1 인력 구성

| 역할 | 수명 | 월급 | 기간 | 총액 |
|------|------|------|------|------|
| **Project Manager** | 1 | $6,000 | 8개월 | $48,000 |
| **Solution Architect** | 1 | $7,000 | 8개월 | $56,000 |
| **Backend Engineers** | 4 | $4,500 | 8개월 | $144,000 |
| **Frontend Engineers** | 3 | $4,000 | 8개월 | $96,000 |
| **DevOps Engineer** | 2 | $5,000 | 8개월 | $80,000 |
| **QA Engineers** | 3 | $3,500 | 8개월 | $84,000 |
| **ML Engineer** | 1 | $5,500 | 6개월 | $33,000 |
| **Security Specialist** | 1 | $6,000 | 4개월 | $24,000 |
| **총 인건비** | - | - | - | **$565,000** |

### 11.2 인프라 비용

| 항목 | 비용/월 | 비용/년 |
|------|--------|--------|
| **개발 환경** | $100 | $1,200 |
| **스테이징** | $500 | $6,000 |
| **프로덕션** | $10,000 | $120,000 |
| **CDN** | $1,000 | $12,000 |
| **도메인 & SSL** | $100 | $1,200 |
| **백업 & 재해복구** | $2,000 | $24,000 |
| **총 인프라 비용** | **$13,700/월** | **$164,400/년** |

### 11.3 소프트웨어 & 라이선스

| 항목 | 비용/년 |
|------|--------|
| **개발 도구 (IDE, Git)** | $5,000 |
| **데이터베이스 라이선스** | $10,000 |
| **모니터링 & 로깅** | $8,000 |
| **보안 도구** | $10,000 |
| **의료 라이브러리** | $5,000 |
| **총 라이선스** | **$38,000/년** |

### 11.4 전체 프로젝트 예산

```
개발 기간: 8개월 (32주)

비용 명세:
- 인건비: $565,000
- 인프라: $164,400 (연간 기준)
- 라이선스: $38,000
- 교육 & 컨설팅: $25,000
- 예비비 (15%): $120,000

총 개발 비용: $912,400
연간 운영 비용: $164,400
```

### 11.5 ROI 분석

```
예상 효과:
- 의료진 생산성: 30% 향상
- 의료 오류: 50% 감소
- 환자 만족도: 85% → 95%
- 재원일수: 10% 단축

경제적 효과 (연간):
- 비용 절감: $500,000
- 수익 증가: $800,000
- 총 효과: $1,300,000

ROI: ($1,300,000 - $912,400) / $912,400 = 42.5%
회수 기간: 8.5개월
```

---

## 12. 위험 및 완화 전략

### 12.1 기술적 위험

| 위험 | 확률 | 영향 | 완화 전략 |
|------|------|------|---------|
| ECG 신호 처리 정확성 | 중간 | 높음 | 의료진 자문, 철저한 검증 |
| 대규모 데이터 관리 | 중간 | 높음 | 시계열 DB, 샤딩 전략 |
| 보안 취약점 | 낮음 | 높음 | 정기적 감사, SAST/DAST |
| 성능 병목 | 중간 | 중간 | 부하 테스트, 캐싱 전략 |

### 12.2 조직적 위험

| 위험 | 확률 | 영향 | 완화 전략 |
|------|------|------|---------|
| 인력 확보 어려움 | 중간 | 높음 | 조기 모집, 연수 계획 |
| 사용자 저항 | 중간 | 중간 | 변경관리, 교육, 커뮤니케이션 |
| 규정 변경 | 낮음 | 높음 | 법률 검토, 유연한 설계 |

---

## 13. 성공 기준 및 KPI

### 13.1 기술적 KPI

```
- 시스템 가용성: > 99.9%
- 응답 시간: < 200ms (P95)
- 에러율: < 0.1%
- 신호 손실률: 0%
- 데이터 정확성: > 99.5%
```

### 13.2 비즈니스 KPI

```
- 사용자 채택률: > 80%
- 일일 활성 사용자: > 500명
- 의료 오류 감소: > 40%
- 사용자 만족도: > 4.5/5.0
- 시스템 이용률: > 70%
```

---

## 14. 후속 단계

### Phase 2 (월 12-18개월)
- 모바일 앱 개발
- 원격 진료 기능
- AI 진단 보조
- 다중 언어 지원

### Phase 3 (월 18-24개월)
- 웨어러블 기기 연동
- 가정 모니터링
- 빅데이터 분석
- 임상 의사결정 지원

---

## 부록

### A. 기술 용어집

| 약자 | 의미 |
|------|------|
| **ECG** | Electrocardiogram (심전도) |
| **HIPAA** | Health Insurance Portability and Accountability Act |
| **DICOM** | Digital Imaging and Communications in Medicine |
| **HL7** | Health Level 7 (의료 정보 표준) |
| **RTO** | Recovery Time Objective (복구 시간) |
| **RPO** | Recovery Point Objective (복구 지점) |
| **SLA** | Service Level Agreement (서비스 수준 협약) |
| **QRS** | Heart rhythm complex component |
| **HRV** | Heart Rate Variability (심박 변이도) |

### B. 참고 자료

- HL7 표준: https://www.hl7.org
- DICOM 표준: https://www.dicomstandard.org
- FDA ECG 가이드: https://www.fda.gov
- HIPAA 규정: https://www.hhs.gov/hipaa

---

**문서 작성**: 2026년 1월 16일  
**최종 검토**: 예정  
**승인자**: (서명 필요)

---

*이 설계 문서는 프로토타입이며, 실제 구현 시 요구사항 변경 및 추가가 발생할 수 있습니다.*
