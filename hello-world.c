#include <stdio.h> 
#include <stdlib.h>
#include <limits.h> 
#include <float.h>
#include <ctype.h>

#define UPPER 300
#define LOWER 0
#define IN 1 /* inside a word */
#define OUT 0 /* outside a word */
#define MAXLINE 1000
#define TAB_WIDTH 4
#define MAX_COLUMN 10

int max; /* maximum length seen so far */
int len;
char line[MAXLINE]; /* current input line */
char longest[MAXLINE]; /* longest line saved */

//  float F2C(float fahr){
//   if (fahr == 0){return (1.0-32.0)*(5.0/9.0);}
//   else{return (fahr-32.0)*(5.0/9.0);}
// }

// float C2F(float celsius){
//   return celsius/(5.0/9.0) + 32.0;
// }

/* getline: read a line into s, return length */
// int getline(char s[], int lim){
//   int c, i;
//   for (i=0; i < lim-1 && (c=getchar())!=EOF && c!='\n'; ++i){
//     s[i] = c;
//   }
//   if (c == '\n') {
//       s[i] = c;
//       ++i;
//     }
//     s[i] = '\0';
//     return i;
// }

/* copy: copy 'from' into 'to'; assume to is big enough */
// void copy(char to[], char from[]){
//   int i;
//   i = 0;
//   while ((to[i] = from[i]) != '\0'){++i;}
// }

void reverse(int s, char line[]){
  char temp;
  int left = 0, right = s;
  while (left < right){
    right--;
    temp = line[left];
    line[left++] = line[right];
    line[right] = temp;
  }
}

// the extern var versions that dont require params
void copy(void){
  int c, i;
  extern char line[], longest[];
  i = 0;
  while ((longest[i] = line[i]) != '\0'){++i;}
}

// int getline(void){
//   int c, i;
//   extern char line[];
//   for (i=0; i < MAXLINE-1 && (c=getchar())!=EOF && c!='\n'; ++i){
//     line[i] = c;
//   }
//   if (c == '\n') {
//       line[i] = c;
//       ++i;
//     }
//     line[i] = '\0';
//     return i;
// }

void detab(void){
  int spaces_to_add, col = 0;
  extern char line[];
  extern int len;
  for (int i = 0; i < len; i++){

      if (line[i] == '\t'){
        spaces_to_add = TAB_WIDTH - (col%TAB_WIDTH);
        for (int j = 0; j < spaces_to_add; j++){
          putchar(' ');
        }
      }
      else{
        putchar(line[i]);

        if (line[i] == '\n'){
          col = 0;
        }else{
          col++;
        }
      }
    }
}

void entab(void){
  int spaces_to_tab, blanks=0, col=0;
  extern char line[];
  extern int len;
  for (int i = 0; i < len; i++){

      if (line[i] == ' '){
          blanks++;
          continue;
      }
      // while loop is skipped if a blank is seen else it will keep removing the blanks
      while (blanks>0){
        // a c e f _ _ _ _ _ b -> 
        spaces_to_tab = TAB_WIDTH - (col % TAB_WIDTH); 

        // if there is available spaces to be converted into tabs, apply the tabs else put the spaces back
        if (blanks >= spaces_to_tab && spaces_to_tab > 1){
          putchar('\t');
          col += spaces_to_tab;
          blanks -= spaces_to_tab;
        }else{
            putchar(' ');
            col++;
            blanks--;
        }
      }

      putchar(line[i]);

      if (line[i] == '\n'){
        col = 0;
      } else if (line[i] == '\t'){
        col += TAB_WIDTH - (col%TAB_WIDTH);
      }else{
        col++;
      }
    }
}

// you need more practice
// Rewrite fold() from scratch without looking at your previous implementation.
// Explain what every variable represents and how it changes during execution.
// Modify the program to handle tabs and existing newline characters correctly.

void fold(){
  /*start -  the index of the pointer, it moves after it is cleared
  col - a counter to check if it reaches 10 characters before resettin to 0 and also a count of actual chars placed on the screen excluding the spaces and tabs
  last_blank - the most recent index of the tab or space 
  */
  int start=0, col = 0, last_blank=-1, i=0;
  extern char line[];
  extern int len;

  while (i < len){
    if (line[i] == ' ' || line[i] == '\t'){
      last_blank = i;
      i++;
    }

    if (col == MAX_COLUMN){
      if (last_blank > start){
        for (int j = start; j < last_blank; j++){
          putchar(line[j]);
        }
        putchar('\n');
        start = last_blank+1; //ensures the space is skipped preventing it from being printed out in the next line
        i = start;
        col = 0; //reset
      }else{
        for (int j = start; j < i; j++){
          putchar(line[j]);
        }
        putchar('\n');
        start = i;
        last_blank = -1;
        col=0; //reset
      }

    }else{
      col++;
      i++;
    }

  }
for (int j = start; j < len; j++){
    putchar(line[j]);
  }

}

/* atoi: convert s to integer */
int my_atoi(char s[]){

int digit=0, result=0;

int i = ((s[0] == '0' && s[1] == 'x') || (s[0] == '0' && s[1] == 'X')) ? 2 : 0;
for (; s[i]; i++){
  if (s[i] >= '0' && s[i] <= '9'){
    digit = s[i] - '0';
  }else if (s[i] >= 'a' && s[i] <= 'f'){
    digit = s[i] - 'a' + 10;
  }else{
    digit = s[i] - 'A' + 10;
  }

  result = result * 16 + digit;
}
return result;
}

void squeeze(char s[], int c)
{
int i, j;
for (i = j = 0; s[i] != '\0'; i++){
  if (s[i] != c){
    s[j++] = s[i];
  }
}
s[j] = '\0';
}

void alt_squeeze(char s1[], char s2[])
{
int i, j, k, l;
for (i = 0; s2[i] != '\0'; i++){
  for (j = k = 0; s1[j] != '\0'; j++){
    if (s1[j] != s2[i]){
      s1[k++] = s1[j];
    }
  }
}
s1[k] = '\0';
printf("result: ");
for (l = 0; l < k; l++){
  putchar(s1[l]);
}
putchar('\n');
}

int any(char s1[], char s2[]){
  int i, j;

  for (i = 0; s1[i] != '\0'; i++){
    for (j = 0; s2[j] != '\0'; j++){
      if (s1[i] == s2[j]){
        return i;
      }
    }
  }
  return -1;
}

void printbits(unsigned int n)
{
    unsigned int i;
    for (i = 1u << 7; i > 0; i >>= 1) {
        printf("%d", (n & i) != 0);
    }
    printf("\n");
}

unsigned getbits(unsigned x, int p, int n)
{
return (x >> (p+1-n)) & ~(~0 << n);
}

unsigned setbits(unsigned x, int p, int n, unsigned y){
  int x_cleared = x & ~(~(~0 << n) << (p+1-n));
  int y_mask = (y&~(~0 << n)) << (p+1-n);
  return x_cleared | y_mask;
}

unsigned invert(unsigned x, int p, int n){
  return x ^ (~(~0 << n) << (p+1-n));
}

unsigned rightrot(unsigned x, int n){
  return (182 >> 2) | 182 << (8-n);
}

int bitcount(unsigned x){
  int b;
  for (b=0; x!= 0; x >>=1){
    if (x & (01)){ // checks if the last bit is 1 so its checking against 00000001
      b++;
    }
  }
  return b;
}

int bitcount_faster(unsigned x){
  int b;

  for (b=0; x!= 0; x &= (x-1)){ // deletes right most one bit, skips if bit is 0, only counts the deleted ones
    b++;
  }
  return b;
  
}

int lower(int c){
  return (c >= 'A' && c <= 'Z') ? c + 'a' - 'A' : c;
}


int binsearch(int x, int v[], int n){
  int low, high, mid;

  low = 0;
  high = n-1;
  while (low <= high){ 
    mid = (low+high)/2; //get middle idx
    if (x < v[mid]){ //if the target is less than mid, set the upper bound to the mid
      high = mid - 1;
    }else if (x > v[mid]){ //if its more than mid, set the low forward to the mid
      low = mid+1;
    }
    else{
      return mid;
    }
  }
  return -1;
}

int binsearch_optimised(int x, int v[], int n){
  int low, high, mid;

  low = 0;
  high = n-1;

  while (low <= high){ 
    mid = (low+high)/2; //get middle idx
    if (x < v[mid]){
      high = mid - 1;
    }else{
      low = mid+1;
    }
  }
  if (x == v[high]){
    return high;
  }
  return -1;
}

void escape(char s[], char t[]){
  int i, j = 0;

  for (i = 0; t[i] != '\0'; i++){
    switch(t[i]){
      case '\n':
        s[j++] = '\\';
        s[j++] = 'n';
        break;

      case '\t':
        s[j++] = '\\';
        s[j++] = 't';
        break;
      default:
        s[j++] = t[i];
        break;
    }
  }
  s[j++] = '\0';

  for (int k = 0; k < j; k++){
    putchar(s[k]);

  }
}


void epacse(char t[], char s[]){
  int i, j = 0;

  for (i = 0; s[i] != '\0'; i++){
    switch(s[i]){
      case '\\':
        switch (s[i+1]){
          case 'n':
            t[j++] = '\n';
            i++;
            break;
          case 't':
            t[j++] = '\t';
            i++;
            break;
        }
        break;
      default:
        t[j++] = s[i];
        break;
    }
  }
  t[j++] = '\0';

  for (int k = 0; k < j; k++){
    putchar(t[k]);

  }



}

void expand(char s1[], char s2[]){
  int start, end, i, j, k=0;
  for (i = 0; s1[i] != '\0'; i++){
    // base case
    if (s1[i] == '-' && i > 0 && s1[i+1] != '\0'){
        // get the chars of that start and end
        
        if (s2[k-1] == s1[i-1]){
          start =(int)s1[i-1]+1;
        }else{
          start =(int)s1[i-1];
        }
        end = (int)s1[i+1];

        for (j = start; j <= end; j++){
          s2[k++] = (char)j;
        }
      }
    // if the start or end ends with - with no continuation append the -
    else if (s1[i] == '-' && (i == 0 || s1[i+1] == '\0')){
        s2[k++] = s1[i];
      }

    }
  for (int l = 0; l < k;l++){
    putchar(s2[l]);
  }

}

/* itoa: convert n to characters in s */
 void itoa_exercise(int n, char s[])
  {
  int i = 0, sign;
  sign = n;
  do {
  s[i++] = ((n % 10 > 0) ? n % 10 : -(n%10)) + '0';
  } while ((n /= 10) != 0);
  
  if (sign < 0){
    s[i++] = '-';
  }

  s[i] = '\0';
  // reverse(i, s);
  for (int l = 0; l < i;l++){
    putchar(s[l]);
  }

 } 

void itob(int n, char s[], int b ){
  int i = 0, sign = 0, power = 8;
  char hex[] = "0123456789ABCDEF";
  sign = n;
  switch (b){
    case (2):
        while (power != 0){
          s[i++] = ((n & (1 << power--)) > 0) ?  '1' : '0';
        }
        if (sign < 0){
          s[i++] = '-';
        }
        s[i] = '\0';
        for (int l = 0; l < i;l++){
          putchar(s[l]);
        }
        break;
    case (8):
      while (n != 0){
        s[i++] = n%8 + '0';
        n /= 8;

      }
      if (sign < 0){
          s[i++] = '-';
        }
      s[i] = '\0';
      reverse(i, s);
      
      break;
    case (10):
      while (n != 0){
        s[i++] = ((n % 10 > 0) ? n % 10 : -(n%10)) + '0';
         n /= 10;
      }
      if (sign < 0){
        s[i++] = '-';
      }
      s[i] = '\0';
      for (int l = 0; l < i;l++){
          putchar(s[l]);
        }
      
      break;
      
    case (16):

     while (n != 0){
        s[i++] = (char)hex[n%16];
        n /= 16;

      }
      if (sign < 0){
          s[i++] = '-';
        }
      s[i] = '\0';
      reverse(i, s);
      
      break;
      
  }

}

 void itoa_ex3_6(int n, char s[], int w)
  {
  int i = 0, sign, pad;
  char t[w];
  sign = n;
  do {
  s[i++] = ((n % 10 > 0) ? n % 10 : -(n%10)) + '0';
  } while ((n /= 10) != 0);
  
  if (sign < 0){
    s[i++] = '-';
  }

  s[i] = '\0';
  pad = w-i; //its 2

  reverse(i, s);

  for (int k = 0; k < pad; k++){
    t[k] = ' ';
  }

  for (int l = pad; l <= w; l++){
    t[l] = s[l-pad];
  }


  for (int m = 0; m < w;m++){
    putchar(t[m]);
  }

 } 

int strindex(char s[], char t){

  int i, len;

  // count the len of str
  for (len = 0; s[len] != '\0'; len++);


  // count from the back
  for (i = len-1; i>=0; i--){
    if (s[i] == t){
      return i;
    }
  }

  return -1;

}

double pow_ex4_2(int sign, int exp){
  double res = 1.0;

  if (sign == -1){
    for (int i = 0; i < exp; i++){
    res /= 10.0;
    }
  }else{
    for (int i = 0; i < exp; i++){
    res *= 10.0;
    }
  
  }

  return res;
}

/* atof: convert string s to double */
 double atof_ex4_2(char s[]){
  double val, power, exp_val, exp_power;
  int i, sign, exp_sign;
  for (i = 0; isspace(s[i]); i++); /* skip white space */
  
  sign = (s[i] == '-') ? -1 : 1;
  if (s[i] == '+' || s[i] == '-'){
    i++;
  }
  
  for (val = 0.0; isdigit(s[i]); i++){
    val = 10.0 * val + (s[i] - '0');
  }
  
  if (s[i] == '.'){
    i++;
  }
  
  for (power = 1.0; isdigit(s[i]); i++) {
    val = 10.0 * val + (s[i] - '0');
    power *= 10;
  }

  if (s[i] == 'e'){
    i++;
  }

  exp_sign = (s[i] == '-') ? -1 : 1;
  if (s[i] == '+' || s[i] == '-'){
    i++;
  }

  for (exp_val = 0.0; isdigit(s[i]); i++){
    exp_val = 10.0 * exp_val + (s[i] - '0');
  }
  return (sign * val / power) * pow_ex4_2(exp_sign, exp_val);
 } 

int main() 
   { 


    //  exercise 1-6
    // int c;
    // c = getchar();
    // printf("%d", c != EOF); // its always 1 because there is no EOF in a text input
    
    // exercise 1-7
    // printf("%d", EOF); // its -1

    // exercise 1-8
    // int c, nb, nt, nl;
    // nb = nt = nl = 0;
    // while ((c = getchar()) != EOF){
    //   if (c == '\n'){
    //     ++nl;
    //   } else if (c == ' '){
    //     ++nb;
    //   }else if (c == '\t'){
    //     ++nt;
    //   }
    // }
    // printf("new lines: %d, tabs: %d, blanks: %d", nl, nt, nb);

    // exercise 1-9
    // int c, isTrailing = 0;
    // while ((c = getchar()) != EOF){
    //   if (isTrailing == 1 && c == ' '){
    //     continue;
    //   }else if (isTrailing == 0 && c == ' '){
    //     isTrailing = 1;
    //     putchar(c);
    //   }else if (c != ' '){
    //     isTrailing = 0;
    //     putchar(c);
    //   }
    // }

    // exercise 1-10
    // int c;
    // while ((c = getchar()) != EOF){
    //   if (c == '\b'){
    //     printf("\\b");
    //   }else if (c == '\t'){
    //     printf("\\t");
    //   }else if (c == '\\'){
    //     printf("\\\\");
    //   }
    //   putchar(c);
    // }

    // exercise 1-12
    // int c, state;
    // state = OUT;
    // while ((c = getchar()) != EOF){
    //   if (c == ' ' || c == '\n' || c == '\t'){
    //     state = OUT; 
    //   }else if (state == OUT){
    //     state = IN;
    //     printf("\n");
    //     putchar(c);
    //   }else if (state == IN){
    //     putchar(c);
    //   }
    // }
    // exercise 1-13
    // int c, state, ndigit[10], nc = 0;
    // state = OUT;
    // for (int i = 0; i < 10; i++){
    //   ndigit[i] = 0;
    // }
    // while ((c = getchar()) != EOF){
    //   if (c == ' ' || c == '\n' || c == '\t'){
    //     if (state == IN){
    //       ndigit[nc]++;
    //     }
    //     state = OUT;
    //     nc = 0;   
    //   } //start of word
    //   else if (state == OUT){
    //     state = IN;
    //     nc++;
    //   }else if (state == IN){
    //     nc++;
    //   }
    // }
    // horizontal
    // for (int i = 0; i < 10; i++){
    //   if (ndigit[i] == 0){
    //     printf("-");
    //   }else{
    //     for (int j = 0; j < ndigit[i]; j++){
    //     printf("*");
    //   }
    //   }
    //   printf("\n");
    // }
    // vertical
    // for (int r=0; r < 10; r++){
    //   printf("\n");
    //   int threshold = 10 - r;
    //   for (int c = 0; c < 10; c++){
    //     if (ndigit[c] >= threshold){
    //       printf("*");
    //     }else if (ndigit[c] == 0){
    //       printf("-");
    //     }else{
    //       printf("-");
    //     }
    //   }
    // }

    // exercise 1-14
    // int c, state ,ndigit[26];
    // state=OUT;
    // for (int i = 0; i < 26; i++){
    //   ndigit[i] = 0;
    // }
    // while ((c = getchar()) != EOF){
    //   if (c == ' ' || c == '\n' || c == '\t'){
    //     state = OUT;
    //   } //start of word
    //   else if (state == OUT){
    //     state = IN;
    //     ndigit[c - 97]++;
    //   }else if (state == IN){
    //     ndigit[c - 97]++; 
    //   }
    // }
    // // vertical
    // for (int r=0; r < 26; r++){
    //   printf("\n");
    //   int threshold = 26 - r;
    //   for (int c = 0; c < 26; c++){
    //     if (ndigit[c] >= threshold){
    //       printf("*");
    //     }else if (ndigit[c] == 0){
    //       printf("-");
    //     }else{
    //       printf("-");
    //     }
    //   }
    // }
    // printf("\nabcdefghijklmnopqrstuvwxyz");

    // exercise 1.15 skipped
    
    // exercise 1.16
    // #define MAXLINE 1000
    // int len, isTrailing = 0; /* current line length */
    // int max; /* maximum length seen so far */
    // char line[MAXLINE]; /* current input line */
    // char longest[MAXLINE]; /* longest line saved here */
    // max = 0;
    // while ((len = getline(line, MAXLINE)) > 0){
    //   if (len > max) {
    //     max = len;
    //     copy(longest, line);
    //   }
    // }
    // if (max > 0){
    //     printf("%s", longest);
    //   } /* there was a line */
    //   return 0; 

    // exercise 1.17
    // while ((len = getline(line, MAXLINE)) > 0){
    //   if (len > 80) {
    //     printf("%s", line);
    //   }
    // }
    //   return 0; 

    // exercise 1.18
    // while ((len = getline(line, MAXLINE)) > 0){
    //     for (int i = 0; i < len; i++){
    //       if (line[i] == '\t'){continue;}
    //       if (isTrailing == 1 && line[i] == ' '){continue;}
    //       else if (isTrailing == 0 && line[i] == ' ') {isTrailing=1;putchar(line[i]);}
    //       else if (line[i] != ' '){isTrailing = 0;putchar(line[i]);}   
    //     }
    // }
    //   return 0;

    // exercise 1.19
    // while ((len = getline(line, MAXLINE)) > 0){
    //     reverse(len, line);
    // }
    // return 0;
    
// exercise 1.20
  // while ((len = getline()) > 0){
  //   detab();
  // }
  // return 0; 

// exercise 1.21
// while ((len = getline()) > 0){
//     entab();
//   }
//   return 0;

// exercise 1.22
// while ((len = getline()) > 0){
//     fold();
//   }
//   return 0;



// exercise 1.23 skipped
// exercise 1.24 skipped

//exercise 2.1
// using limits.h
// printf("char: %d to %d\n", CHAR_MIN, CHAR_MAX);
// printf("signed char: %d to %d\n", SCHAR_MIN, SCHAR_MAX);
// printf("unsigned char: 0 to %d\n", UCHAR_MAX);
// printf("short: %d to %d\n", SHRT_MIN, SHRT_MAX);
// printf("unsigned short: 0 to %d\n", USHRT_MAX);
// printf("int: %d to %d\n", INT_MIN, INT_MAX);
// printf("unsigned int: 0 to %d\n", UINT_MAX);
// printf("long: %d to %d\n", LONG_MIN, LONG_MAX);
// printf("long: 0 to %d\n", ULONG_MAX);


//exercise 2.2 - accomplish without using && or ||
// for (int i=0; i < lim-1 && (c=getchar()) != '\n' && c != EOF; ++i) {
//   s[i] = c; 
//  
// char s[MAXLINE];
// int lim = MAXLINE, c, i = 0;
// while (i < lim-1){
//   c=getchar();
//   if (c == EOF){
//     break;
//   }
//   else if (c == '\n'){
//     break;
//   }
//   else{
//     s[i] = c;
//     i++;
//   }
// }

//exercise 2.3
// char s[MAXLINE];
// int lim = MAXLINE, c=0, i = 0, result = 0;
// while (c != EOF){
//   while ((c=getchar()) != '\n') {
//     s[i] = c;
//     i++;
//   }
//   s[i] = '\0';
//   printf("%d\n", my_atoi(s));
//   i = 0;
// }

// exercise 2.4
// char s1[MAXLINE], s2[MAXLINE];
// int lim = MAXLINE, c=0, i = 0, result = 0;
// while (c != EOF){
//   // first string
//   printf("Please enter the first string: ");
//   while ((c=getchar()) != '\n') {
//     s1[i] = c;
//     i++;
//   }
//   i = 0; //reset
//   // second string
//   printf("Please enter the second string: ");
//   while ((c=getchar()) != '\n') {
//     s2[i] = c;
//     i++;
//   }
//   i = 0;
//   alt_squeeze(s1,s2);
// }

// exercise 2.5
// char s1[MAXLINE], s2[MAXLINE];
// int lim = MAXLINE, c=0, i = 0, result = 0;
// while (c != EOF){
//   // first string
//   printf("Please enter the first string: ");
//   while ((c=getchar()) != '\n') {
//     s1[i] = c;
//     i++;
//   }
//   s1[i] = '\0';
//   i = 0; //reset
//   // second string
//   printf("Please enter the second string: ");
//   while ((c=getchar()) != '\n') {
//     s2[i] = c;
//     i++;
//   }
//   s2[i] = '\0';
//   i = 0;
//   printf("%d\n", any(s1, s2));
// }

// 128 64 32 16 8 4 2 1
// 0 0 0 0 1 1 1 1


// exercise 2.6
// printbits(182);
// printbits(13);
// printbits(setbits(182, 4, 3, 13));

// exercise 2.7
// printbits(182);
// printbits(invert(182, 4, 3));

// exercise 2.8
// printbits(182);
// printbits(rightrot(182, 2));

// exercise 2.9
// printbits(176);
// printf("%d\n", bitcount(176));
// printf("%d\n", bitcount_faster(176));

// exercise 2.10
// char s[MAXLINE];
// int lim = MAXLINE, c=0, i = 0, result = 0;
// while (c !=EOF){
//   while ((c=getchar()) != '\n'){
//     s[i++] = c;
//   }
//   s[i] = '\0';
//   // convert to lower
//   for (int j = 0; j < i; j++){
//     putchar(lower(s[j]));
//   }
//   putchar('\n');
//   i = 0;
// }
      

// exercise 3.1
// function completed

// exercise 3.2
// char s[MAXLINE], t[MAXLINE];
// int lim = MAXLINE, c=0, i = 0;
// while ((c=getchar()) != EOF){
//   t[i++] = c;
// }
// t[i] = '\0';
// escape(s, t);
// now the reverse
// char s[MAXLINE], t[MAXLINE];
// int lim = MAXLINE, c=0, i = 0;
// while ((c=getchar()) != EOF){
//   t[i++] = c;
// }
// t[i] = '\0';
// epacse(s, t);


// exercise 3.3
// char s[MAXLINE], t[MAXLINE];
// int lim = MAXLINE, c=0, i = 0;
// while ((c=getchar()) != '\n'){
//   t[i++] = c;
// }
// t[i] = '\0';
// expand(t, s);

//exercise 3.4
// char s[MAXLINE];
// itoa_exercise(-2147483648, s);

// exercise 3.5
// char s[MAXLINE];
// itob(182, s, 16);

// exercise 3.6
// char s[MAXLINE];
// itoa_ex3_6(99999, s, 5);


// exercise 4.1
// char s[MAXLINE], t[MAXLINE];
// int lim = MAXLINE, c=0, i = 0;
// while ((c=getchar()) != '\n'){
//   t[i++] = c;
// }
// t[i] = '\0';
// printf("%d", strindex(t, 'a'));


// exercise 4.2
// printf("%.10g", atof_ex4_2("123.45e-6"));









return 0;
}




