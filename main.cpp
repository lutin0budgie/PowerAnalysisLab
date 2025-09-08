#include <iostream>
using namespace std;

int callCount = 0;
int multiplyCount = 0;

int naivePower(int x, int n){
  callCount++;

  if(x == 0)
    return 0;
  if (n == 0)
    return 1;
  if (n == 1)
    return x;

  multiplyCount++;
  return x * naivePower(x, n-1);
}


int unoptimizedDCPower(int x, int n){
  callCount++;
  if (x == 0)
    return 0;
  if (n == 0)
    return 1;
  if (n == 1)
    return x;
  

  if (n % 2 == 0){
    //even power
    multiplyCount++; 
    return unoptimizedDCPower(x, n/2) * unoptimizedDCPower(x , n/2);
  }else{
    //odd power
    multiplyCount+=2;
    return x * unoptimizedDCPower(x,n/2) * unoptimizedDCPower(x,n/2);
  }
}


int optimizedDCPower(int x, int n){
  callCount++;
  if (x == 0)
    return 0;
  if (n == 0)
    return 1;
  if (n == 1)
    return x;
  int temp = optimizedDCPower(x, n/2);
  if (n%2 == 0){
    multiplyCount++;
    return temp*temp;
  }else{
    multiplyCount+=2;
    return x*temp*temp;
  }
  }




int main() {
  int x_values[] = {2, 3, 5, 7, 10, 12, 15, 17, 20, 25};
  int n_values[] = {2, 3, 5, 7, 10, 12, 15, 17, 20, 25};

  //csv header
  cout << "x,n,naive_calls,naive_mults,unopt_calls,unopt_mults,opt_calls,opt_mults\n";

  //loop over all pairs

  for (int xi = 0; xi < 10; xi++){
    for (int ni = 0; ni < 10; ni++){
      int x = x_values[xi];
      int n = n_values[ni];


      //naive
      callCount = 0;
      multiplyCount = 0;
      naivePower(x, n);
      int naive_calls = callCount, naive_mults = multiplyCount;


      //unoptimized 
      callCount = 0;
      multiplyCount = 0;
      unoptimizedDCPower(x, n);
      int unopt_calls = callCount, unopt_mults = multiplyCount;


      //optimized 

      callCount = 0;
      multiplyCount = 0;
      optimizedDCPower(x, n);
      int opt_calls = callCount, opt_mults = multiplyCount;

      cout << x << "," << n << ","
           << naive_calls << "," << naive_mults << ","
           << unopt_calls << "," << unopt_mults << ","
           << opt_calls << "," << opt_mults << "\n";



    }
  }

  return 0;
  
}
