/* 구조체는 여러 관련 데이터 형태를 하나로 묶어서 사용한 것.
아래의 예에서 option은 구조체 이름이고, 나머지 변수는 구조체 멤버 변수가 된다.*/

#include <iostream>
using namespace std;

struct option {
	float strike;
	double maturity;
	int position;
	int type;
}; // 구조체나 클래스는 하나의 선언문으로 취급되기 때문에 마지막에 세미콜론 붙여야 함.

void  option1()
{
	struct option longcall = { 100.0, 1.00, 1, 1 }; // longcall은 option 구조체의 변수 이름으로 멤버 변수에 각 값을 대입하여 초기화
	cout << "strike: " << longcall.strike << endl; // 구조체 멤버에 접근하는 방법: 점연산자(.) 사용
	cout << "maturity: " << longcall.maturity << endl;
	cout << "position: " << ((longcall.position)==(1)?("long"):("short")) << endl; // ?는 (longcall.position)==(1)의 참 여부 판단. 참이면 long
	cout << "strike: " << ((longcall.type)==(1)?("call"):("put")) << endl;

}

// 구조체에 메모리관리 적용하기
void option2()
{
	struct option longcall[2]; //크기가 2인 정적배열, 옵션 구조체 2개 저장 가능.
	struct option* longput; 
	/*만약* 로 선언하고 이걸 포인터로 썼다면, 다음과 같이 활용할 수 있음
	longput = &longcall[0]; // longput이 longcall[0]의 주소를 가리키는 꼴
	longput->strike = 500.0; // 이러면 longput을 통해 longcall[0].strike 값 바꿀 수 있음. 
	이는 데이터를 복사한 게 아니라 주소를 복사한 것이기 때문에 원본에 영향을 주는 것. 데이터만 복사하면 둘은 독립적.. */

	longput = new option[1]; //option 구조체 1개를 저장할 수 있는 메모리 공간을 힙에 할당하고, 그 주소를 포인터인 longput에 저장
	// delete[] longput;을 통해 해제하기 전까지 유지

	longcall[0].strike = 100.0; 
	longcall[0].maturity = 1.0;
	longcall[0].position = 1;
	longcall[0].type = 1;

	longcall[1] = longcall[0]; // 대입 연산자, 첫 번째(0번) 저장된 옵션 데이터를 그대로 두 번째(1번) 칸에 넣기

	cout << "strike: " << longcall[1].strike << endl;
	cout << "maturity: " << longcall[1].maturity << endl;
	cout << "position: " << ((longcall[1].type) == (1) ? ("long") : ("short")) << endl;
	cout << "type: " << ((longcall[1].type) == (1) ? ("call") : ("put")) << endl;

	longput[0] = longcall[1];
	longput[0].type = -1; //longcall 값 취하되, type만 put으로 바꾸기

	cout << "strike: " << longput[0].strike << endl;
	cout << "maturity: " << longput[0].maturity << endl;
	cout << "position: " << ((longput[0].position) == (1) ? ("long") : ("short")) << endl;
	cout << "type: " << ((longput[0].type) == (1) ? ("call") : ("put")) << endl;

	delete[] longput;

	/* 정적 동적 헷갈렸던 점
	1) 정적배열은 나한테 출력한 값을 프로그램 종료시까지 계속 메모리 차지하면서 가지고 있음
	2) 동적배열은 delete 전까지 나한테 값 출력해주면서 값 가지고 있고, delete 만나면 메모리 반환하고 나감. 
	메모리 해제는 순서상의 문제. 값 자체는 나한테 보여줌. */
}

// 변수 선언 때 매번 struct를 입력하기 귀찮으면 따로 typedef struct을 정의해서 쓸 수 있다.
// 이러면 원래 변수 만들 때 struct option longcall[2]; 이런 식으로 만들어야 하지만, t_option longcall[2];로 더 간편하게 만들 수 있음.

typedef struct
{
	float strike;
	double maturity;
	int position;
	int type;
}t_option;


// 클래스는 구조체와 유사하지만 조금 다름. 구조체의 맴버는 변수만 들어갈 수 있지만, 클래스는 변수와 함수를 포함.
/* 절차형 프로그램과 객체지향 프로그램의 차이점 : 
전자는 순서도와 같이 프로그램 시작하면 연산처리 순서에 따라 순차적으로 실행문 수행
후자는 데이터와 데이터를 처리하는 함수를 클래스로 묶어 객체를 만들고 얘네끼리 상호작용함
*/ 

//객체지향프로그램 예시 European call option pricing (소스코드 그대로 써보면서 연습)

#include <iostream>
using namespace std;
#include <math.h>

#define PI 3.14159265358979323846

class Cindex {
public: 
	double m_spot;
	double m_vol;
	double m_dividend;
	void get_spot();
	void get_vol();
	void get_dividend();

};

void Cindex::get_spot()
{
	cout << "기초자산가격 :";
	cin >> m_spot;
}

void Cindex::get_vol() {
	cout << "변동성(%) :";
	cin >> m_vol;
	m_vol /= 100.0;
}

void Cindex::get_dividend() {
	cout << "배당률(%) :";
	cin >> m_dividend;
	m_dividend /= 100.0;
}

/* 위처럼 클래스 밖에서 함수를 정의할 수도 있고, 아래처럼 클래스 내에서 바로 정의할 수도 있음.
class Cindex {
	double m_spot;
	void get_spot() {
		cout << "기초자산가격 :";
		cin >> m_spot;
	}
};		*/

class Cyield {
public: 
	double m_RF;
	void get_RF() {
		cout << "무위험이자율(%) :";
		cin >> m_RF;
		m_RF /= 100.0;

	}
};

class Coption {
public: 
	Cindex index; 
	Cyield yield;
	double m_strike;
	double m_maturity;
	double m_optionprice;
	void get_strike();
	void get_maturity();
	double N(double z);
	void european_call(Cindex cindex, Cyield cyield); 

};

void Coption::get_strike()
{
	cout << "행사가격 :";
	cin >> m_strike;
}

void Coption::get_maturity()
{
	cout << "잔존만기(y) :";
	cin >> m_maturity;

}

double Coption::N(double z)
{
	double a1, a2, a3, a4, a5, r, c;

	a1 = 0.319381530;
	a2 = -0.356563782;
	a3 = 1.781477937;
	a4 = -1.821255978;
	a5 = 1.330274429;
	r = 0.2316419;
	c = 1 / sqrt(2 * PI);

	if (z > 100.0) return 1.0; 
	else if (z < -100.0) return 0.0;

	double x = fabs(z); //  fabs는 실수형(float, double)의 절댓값 구하는 함수
	double k = 1.0 / (1.0 + r * x);
	double b = c * exp((-z * z) / 2.0);
	double nv = ((((a5 * k + a4) * k + a3) * k + a2) * k + a1) * k; // 표준정규분포의 CDF 구하는 과정.. 다항식 근사
	nv = 1.0 - b * nv;
	return nv;

}

void Coption::european_call(Cindex cindex, Cyield cyield)
{
	double d1, d2, spot, vol, dividend, RF;
	spot = cindex.m_spot;
	RF = cyield.m_RF;
	dividend = cindex.m_dividend;
	vol = cindex.m_vol;
	
	d1 = (log(spot / m_strike) + (RF - dividend + (vol * vol) / 2.0) * m_maturity) / (vol * sqrt(m_maturity));
	d2 = d1 - vol * sqrt(m_maturity);
	m_optionprice = spot * exp(-dividend * m_maturity) * N(d1)
		- m_strike * exp(-RF * m_maturity) * N(d2);

}

int main()
{
	Cindex index;
	Cyield yield;
	Coption option;

	index.get_spot();
	index.get_vol();
	index.get_dividend();
	yield.get_RF();
	option.get_maturity();
	option.get_strike();
	option.european_call(index, yield);

	cout << "유로피언 콜 옵션 가격 :" << option.m_optionprice << endl;

	/*Q.index와 cindex의 차이는 뭘까..
	내가 이해한 프로세스 : 내가 데이터 입력 -> index가 받고 cindex에 넘겨줌 -> european call 함수가 cindex 값 참조해서 연산함
	void Coption::european_call(Cindex cindex, Cyield cyield) 이렇게 정의가 되어 있으니까 
	만약 european_call(index, yield) 이렇게 쓰면 각각 cindex랑 cyield 값으로 들어가는듯?
	
	*/
}