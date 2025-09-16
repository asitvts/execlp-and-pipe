#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>


int main(){
	
	int fd[2];
	
	if(pipe(fd)==-1){
		perror("error");
		return 1;
	}
	
	
	int id = fork();
	
	if(id==-1){
		printf("error ");
		close(fd[0]);
		close(fd[1]);
		return 1;
	}
	
	if(id == 0){
		
		close(fd[0]);
		
		dup2(fd[1], STDOUT_FILENO);
		close(fd[1]);
		
		execl("/bin/ls", "ls", "-a", "/home/asit/Desktop", NULL);
		
		perror("error");
		
	}
	
	
	int id2 = fork();
	
	if(id2==-1){
		printf("error ");
		close(fd[0]);
		close(fd[1]);
		return 2;
	}
	
	if(id2 == 0){
		
		close(fd[1]);
		
		dup2(fd[0], STDIN_FILENO);
		close(fd[0]);
		
		execlp("grep", "grep","e", NULL);
		
		perror("error");
	}
	
	close(fd[0]);
	close(fd[1]);
	
	wait(NULL);
	wait(NULL);
	

	return 0;
}







