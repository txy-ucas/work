#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
void find (char * path){
    int fd=open(path,O_RDONLY);
    char buf[512];
    int n=0;
    char* p=buf;
    strcpy(p,path);
    p+=strlen(path);
    *(p++)='/';
    struct stat st;
    struct dirent de;
    while(read (fd,de,sizeof(struct stat))==sizeof(struct stat)){
        if (de.inum==0){
            continue;
        }
        else{
            if(fstat(fd,st)<0){
                continue;
            }
            else{
                switch st.type:
                    case T_DEVICE{
                        break;
                    }
                    case T_FILE{
                        fprintf(1,path);
                    }
                    case T_DIR{
                        strcpy(buf,)
                    }
            }
        }
    }



}