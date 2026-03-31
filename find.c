#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
void find (char * path,char* file_name){
    int fd=open(path,O_RDONLY);
    char buf[512];
    char* p=buf;
    strcpy(p,path);
    p+=strlen(path);
    *(p++)='/';
    struct stat st;
    struct dirent de;
    while(read (fd,&de,sizeof(de))==sizeof(de)){
        if (de.inum==0){
            continue;
        }
        strcpy(p,de.name);
        
        
            if(stat(buf,&st)<0){
                continue;
            }
            else{
                switch (st.type){
                    case T_DEVICE:
                        break;
                    
                    case T_FILE:
                    if(strcmp(de.name,file_name)==0){
                        fprintf(1,"%s\n",buf);}
                        break;
                    
                    
                    case T_DIR:
                        if(!((strcmp(de.name,".")==0)||(strcmp(de.name,"..")==0))){
                        
                        
                        find(buf,file_name);
                        break;
                        }
                        
                    
                }
            }
        
    }
    close(fd);
}
int main(int argc, char * argv[]){
    char buf [512]={'.'};
    if (argc!=2){
        fprintf(2,"error\n");
        exit(-1);
    }
    else{
        find(buf,argv[1]);
        exit(0);
    }
}