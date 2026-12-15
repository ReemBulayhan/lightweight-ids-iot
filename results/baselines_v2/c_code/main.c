#include <stdio.h>
int xgboost_compact_20x3_config1_merged_predict(const float *x);
int main(){FILE*f=fopen("/content/drive/MyDrive/Thesis/outputs_v3/baselines_v2/c_code/check_x.bin","rb");float x[13];while(fread(x,sizeof(float),13,f)==13) printf("%d\n",xgboost_compact_20x3_config1_merged_predict(x));return 0;}
