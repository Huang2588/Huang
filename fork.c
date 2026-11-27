#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<string.h>
#include<sys/types.h>
#include<sys/fcntl.h>
#include<sys/mman.h>
#include<regex.h>

char* map_file(const char* file,int* psize)
{
	int fd;
	fd=open(file,O_RDWR);
	int size;
	size=lseek(fd,0,SEEK_END);
	*psize=size;
	char* ptr=NULL;
	ptr=mmap(NULL,size,PROT_READ|PROT_WRITE,MAP_PRIVATE,fd,0);
	close(fd);
	return ptr;

}


int main()
{
	//映射
	char* ptr=NULL;
	int psize;
	ptr=map_file("url.txt",&psize);
	char* copyptr=NULL;
	copyptr=ptr;

	//正则类型的生成
	regex_t preg;
	char* regex_str="<a[^>]*\\?href=\"\\([^\"]\\+\\?\\)\"[^>]*\\?>\\([^<]\\+\\?\\)</a>";
	size_t nmatch=3;
	regmatch_t pmatch[nmatch];
	char name1[1024];
	char name2[1024];
	int err;
	if((err=regcomp(&preg,regex_str,0))>0)
	{
		printf("regcome error.\n");
	
		exit(0);
	}


	//后续使用preg进行数据查询
	while((regexec(&preg,ptr,nmatch,pmatch,0))==0)
	{

		bzero(name1,sizeof(name1));
		bzero(name2,sizeof(name2));
		snprintf(name1,pmatch[1].rm_eo-pmatch[1].rm_so+1,"%s",ptr+pmatch[1].rm_so);
		snprintf(name2,pmatch[2].rm_eo-pmatch[2].rm_so+1,"%s",ptr+pmatch[2].rm_so);
		printf("%s %s \n",name1,name2);
		ptr = ptr + pmatch[0].rm_eo;
	}


	regfree(&preg);
	munmap(copyptr,psize);
	return 0;
}

