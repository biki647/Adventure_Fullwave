#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>


int nnode,npch;
double d0, d1,d2;
int ia, ib, ic;
int i;
int n;
char buf[128];

int main(int argc, char *argv[])
{

  FILE *fp;
  FILE *fpcc;
  char buf[128];



  if((fp = fopen(argv[1],"r")) == NULL)
  {
    printf("Can't open a .pch file\n");
  }

  /* write Results */
   
  if  ( ( fpcc = fopen(argv[2],"w") ) == NULL ) {
    fprintf( stderr, "I can't open a .pcc file \n" ) ;
    exit(1) ;
  }

  
  /* *.pchファイルの節点数情報を取得 */

  fgets(buf, sizeof(buf), fp);
  n=sscanf(buf, "%d", &npch);
  /* 節点数記述、および*c.pccフォーマットに修正 */
  fprintf(fpcc,"%d 0 1\n",npch);

  for(i=0;i<npch; i++){
    fgets(buf, sizeof(buf), fp);
    sscanf(buf, "%lf %lf %lf", &d0,&d1,&d2);
      fprintf(fpcc,"%e %e %e\n",d0,d1,d2);
  }
  /* *c.pccフォーマットに修正 */
  fprintf(fpcc,"0\n");
  fprintf(fpcc,"1\n");
  fprintf(fpcc,"0 0 1\n");

  /* パッチ数情報を取得、 および*c.pccフォーマットに修正 */
  fgets(buf, sizeof(buf), fp);
  n=sscanf(buf, "%d", &nnode);

  /* パッチ個数記述、 および*c.pccフォーマットに修正 */
  fprintf(fpcc,"%d 0 0\n",nnode);

  for(i=0;i<nnode; i++){
    fgets(buf, sizeof(buf), fp);
    sscanf(buf, "%d %d %d", &ia,&ib,&ic);
      fprintf(fpcc,"%d %d %d\n",ia,ib,ic);
  }
  fprintf(fpcc,"0 0 0 0 0 0 0 0 0\n");

  fclose( fp );
  fclose( fpcc );
}
