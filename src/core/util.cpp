#include "util.h"
#include <iostream>
#include <cctype>
#include <cstdlib>

// Primitive helper functions, clamping and screen control functions
int clampInt(int val, int minVal, int maxVal){ 
    if(val>maxVal)
       return maxVal;
    else if(val<minVal)
       return minVal;
    else
       return val;
}
void trimWhitespace(char* str){
   int i=0;
   while(str[i] != '\0' && isspace(str[i]))
      i++;
   int j=0;
   while(str[j] != '\0')
      j++;
   while(j>0 && isspace(str[j-1]))
      j--;
   int k=0;
   while(i < j){
      str[k]=str[i];
      i++;
      k++;}
      str[k] = '\0';
}
bool stringEquals(const char* a, const char* b){
   int i=0;
   while(a[i] != '\0' && b[i] !='\0'){
      if( a[i]==b[i])
         i++;
      else
         return false;}
   if(a[i]=='\0' && b[i]=='\0')
      return true;
   else
      return false;
}
void printHeader(const char* title){
    std::cout << title<<"\n";
}
void clearScreen(){
   system("clear");
}
