#include <bits/stdc++.h>
#include <immintrin.h>
#pragma GCC target("avx2,bmi,bmi2")
using namespace std;
alignas(64) int T[4096],U[8*1024],S[1024];
#define RUN(name,n,...) {unsigned long long best=~0ull;for(int rep=0;rep<9;rep++){unsigned long long t=__rdtsc();for(int i=0;i<4096;i++){__VA_ARGS__}t=__rdtsc()-t;best=min(best,t);}printf("%-28s %.1f cycles\n",name,best/4096./(n));}
int main(){
 mt19937 g(5);for(int&x:T)x=g()&4095;for(int&x:U)x=g()&4095;
 __m256i acc=_mm256_setzero_si256(),chain=acc;
 RUN("gather throughput",1,__m256i ix=_mm256_load_si256((__m256i*)(U+8*(i&1023)));acc=_mm256_add_epi32(acc,_mm256_i32gather_epi32(T,ix,4));)
 RUN("gather latency chain",1,chain=_mm256_i32gather_epi32(T,_mm256_and_si256(chain,_mm256_set1_epi32(4095)),4);)
 RUN("8 loads + inserts",1,const int*p=U+8*(i&1023);__m128i a=_mm_insert_epi32(_mm_insert_epi32(_mm_insert_epi32(_mm_cvtsi32_si128(T[p[0]]),T[p[1]],1),T[p[2]],2),T[p[3]],3),b=_mm_insert_epi32(_mm_insert_epi32(_mm_insert_epi32(_mm_cvtsi32_si128(T[p[4]]),T[p[5]],1),T[p[6]],2),T[p[7]],3);acc=_mm256_add_epi32(acc,_mm256_inserti128_si256(_mm256_castsi128_si256(a),b,1));)
 RUN("8 loads + unpack",1,const int*p=U+8*(i&1023);__m128i a=_mm_unpacklo_epi64(_mm_unpacklo_epi32(_mm_loadu_si32(T+p[0]),_mm_loadu_si32(T+p[1])),_mm_unpacklo_epi32(_mm_loadu_si32(T+p[2]),_mm_loadu_si32(T+p[3]))),b=_mm_unpacklo_epi64(_mm_unpacklo_epi32(_mm_loadu_si32(T+p[4]),_mm_loadu_si32(T+p[5])),_mm_unpacklo_epi32(_mm_loadu_si32(T+p[6]),_mm_loadu_si32(T+p[7])));acc=_mm256_add_epi32(acc,_mm256_inserti128_si256(_mm256_castsi128_si256(a),b,1));)
 int z=0;RUN("8 scalar loads summed",1,const int*p=U+8*(i&1023);z+=T[p[0]]+T[p[1]]+T[p[2]]+T[p[3]]+T[p[4]]+T[p[5]]+T[p[6]]+T[p[7]];)
 RUN("8 stores then vector load",1,for(int l=0;l<8;l++)((volatile int*)S)[l]=i+l;acc=_mm256_add_epi32(acc,_mm256_loadu_si256((__m256i*)S));)
 RUN("vector stores, spanning load",1,_mm256_storeu_si256((__m256i*)(S+64),acc);_mm256_storeu_si256((__m256i*)(S+72),acc);acc=_mm256_add_epi32(acc,_mm256_loadu_si256((__m256i*)(S+67)));)
 RUN("vector store, same load",1,_mm256_storeu_si256((__m256i*)(S+64),acc);asm volatile("":::"memory");acc=_mm256_add_epi32(acc,_mm256_loadu_si256((__m256i*)(S+64)));)
 int bp=0;RUN("random branch",1,if(T[(i*7)&4095]&1)bp+=i;else bp^=z;asm volatile("":"+r"(bp));)
 alignas(32) int o[8];_mm256_store_si256((__m256i*)o,_mm256_add_epi32(acc,chain));printf("%d\n",(o[0]+z+bp)&1);
}
