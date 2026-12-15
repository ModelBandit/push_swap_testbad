# Stack 환경에서의 각 정렬 알고리즘의 명령어 기반 동작 복잡도 측정

## 1차 목표
1. 사용될 모든 알고리즘의 명령어 복잡도를 측정
2. 가장 잘 나온 알고리즘을 사용하여 과제 완성

### 1차 실험
테스트 완료 현황: bubble, selection, insertion, merge, quick, radix.

basic: 통칭 기본 정렬 알고리즘에 해당하는 알고리즘
complex: 흔히 고급정렬하면 나오는 merge와 quick. 그리고 radix로 실험

실험 순서
basic -> complex -> medium

사유: 익숙한 알고리즘부터 컨버팅한 뒤, 새 알고리즘을 적용해볼 생각으로 설계함.

1차 실험 중단 사유: heap정렬 작성 중 명령어 코스트가 오르면서 단순히 알려진 정렬 알고리즘으로 하기에는 무리가 있다고 판단함

대처: 다른 정렬 알고리즘이나 보조할 다른 알고리즘에 대한 조사 시작.
결과: 42에서 나온 명령어 기반에 최적화된 알고리즘을 찾아냄. 해당 알고리즘들은 대부분 기존 알고리즘에 다른 알고리즘을 섞어낸 결과물이였음. 그에따라 현 실험을 중단하고 최적화된 몇몇 알고리즘을 조사하고 적용하는 방향으로 수정함.

### 1차 실험 결과
실험환경: contents 랜덤 정수 100개, stack, doubly circular List

#### basic algorithm
기본 정렬 알고리즘. 0~n까지 n번 동안 반복되다보니 전체적으로 빅O는 n²임.
다만 삽입같은 경우, 현재 두 스택을 오가는 바람에 2n만큼 움직이긴하지만 원본 삽입 정렬처럼 낮은  복잡도가 나옴
##### 버블
compare: 4950
push: 0
swap: 2597
rot_rrot: 9900
commands: 12497
##### 선택
compare: 4950
push: 0
swap: 2597
rot_rrot: 14000
commands: 16597
##### 삽입
compare: 2694
push: 200
swap: 0
rot_rrot: 4980
commands: 5180
##### 삽입 best
compare: 99
push: 200
swap: 0
rot_rrot: 0
commands: 200

#### complex algorithm
고급 정렬 알고리즘. 평균 nlogn이 나오는 알고리즘들이지만 명령어 기반으로 동작하다보니 몇몇 작업에서 과도한 rotate커맨드가 요구됨. 전반적으로 비교 발생이 적으나 그에 맞는 커맨드가 발생하지는 않음

##### 병합
compare: 542
push: 1344
swap: 0
rot_rrot: 14382
commands: 15726

병합: 비교연산은 적음. 다만 3depth부터 연속된 노드에 접근하지 못하다보니 과도한 rot로 병목이 발생함.

##### 퀵 base
compare: 722
push: 652
swap: 0
rot_rrot: 7457
commands: 8109

##### 퀵 improve
compare: 818
push: 552
swap: 7
rot_rrot: 1146
commands: 1705

퀵: 뭔가 잘못나오는데 기억도 안나서 되새길겸 고쳤는데 예전에 한거랑 다르긴한데 고쳤고 더 나아졌다.