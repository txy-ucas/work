#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
void find(char * path ,char * file_name){
    char buf[512];
    int fd;
    if((fd=open(path,O_RDONLY))<0){
        fprintf(2,"error");
        return;
    };
    struct dirent de;
    struct stat st;
    int n;
    char * p=buf;
    strcpy(buf,path);
    p+=strlen(path);
    *p='/';
    p++;
    while(read(fd,&de,sizeof(de))==sizeof(de)){
        if(de.inum==0){
            continue;
        }
        memmove(p,de.name,sizeof(de.name));
        *(p+sizeof(de.name))='\0';
        if((n=stat(buf,&st))!=0){
            continue;
        }ß
        switch (st.type){
            case T_DEVICE:
            case T_FILE:
                    if(strcmp(p,file_name)==0){  
                        fprintf(1,"%s\n",buf);
                    }
                    break;
                    
            case T_DIR:
                    if((strcmp(p,".")==0)||(strcmp(p,"..")==0)){
                        continue;
                    } 
                    if(strcmp(de.name,file_name)==0){
                        fprintf(1,"%s\n",buf);
                    }
                                     
                    find(buf,file_name);
                    break;
        }
    }
    close(fd);
}
int main(int argc,char* argv[]){
    if (argc!=2){
        fprintf(2,"error\n");
        exit(-1);
    }
    else{
        find(".",argv[1]);
        exit(0);
    }

}