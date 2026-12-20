#include <iostream>
#include <vector>
#include <queue>

struct BufferType{
  long long int X;
  long long int Depth;
};

long long int bfs(long long int, long long int);

int main(int argc, char* argv[]){
  long long int A, B;
  scanf("%lld %lld", &A, &B);
  
  printf("%lld", bfs(A, B));
  
  return 0;
}

long long int bfs(long long int start, long long int target){
  std::queue<struct  BufferType> buffer;
  
  buffer.push({start, 0});
  
  while(!buffer.empty()){
    struct BufferType current = buffer.front();
    buffer.pop();
    
    if(current.X <= 0 || current.X > target){
      continue;
    }
    
    if(target == current.X){
      return current.Depth+1;
    }
    
    buffer.push({current.X * 2, current.Depth+1});
    buffer.push({current.X * 10 + 1, current.Depth+1});
  }
  
  return -1;
}
