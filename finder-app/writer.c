
/*
ECEA 5305
Assignment 2: File Operations and Cross Compiler
David Santos
December 7, 2026
*/
#include <syslog.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main(int argc,char *argv[]) {


    // setup logger
    openlog("writer", LOG_PID | LOG_CONS, LOG_USER);

    // retrieve arguments
    if (argc < 3){
        syslog(LOG_ERR,"file path or string to write not specified");
        closelog();
        return 1;
    }

    char *writefile = argv[1];
    char *writestr = argv[2];


    int fd = open(writefile, O_RDWR | O_CREAT | O_TRUNC, 0644);

     
    if(fd == -1) {
        syslog(LOG_ERR,"Unable to open file:%m");
        closelog();
        return 1;
    }
    
    syslog(LOG_DEBUG,"Writing %s to %s",writestr,writefile);
    int write_status = write(fd,writestr,strlen(writestr));
    if(write_status == -1) {
        syslog(LOG_ERR,"Unable to write to file");
        closelog();
        return 1;
    }


    int status = close(fd);
    if(status == -1) {
        syslog(LOG_ERR,"Unable to close file");
        closelog();
        return 1;
    }

    closelog();
    return 0;
}



