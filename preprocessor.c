
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
int count=0,store=0;
void*macro_rep(char(*ptr)[200],char*macro);
void*header(FILE*prepi,char*header);
void*remove_line(char(*ptr)[200],int i,int j);
void*write_on_prep(char(*ptr)[200],char*prep);
void*readfile(char*source,char(*ptr)[200]);
int main(int argc,char*argv[])
{
        if(argc!=3)
        {
                printf("wrong input\n");
                printf("exe <.c file > <.i file>\n");
                exit(0);
        }
        else
        {
                char (*ptr)[200]=NULL;
                ptr=readfile(argv[1],ptr);
                ptr=write_on_prep(ptr,argv[2]);
        }
}
void*readfile(char*source,char(*ptr)[200])
{
        int i=0;
        FILE*src=NULL;
        char readline[200];
        src=fopen(source,"r");
        if(src==NULL)
        {
                printf("file failed to openb\n");
                exit(0);
        }
        while(fgets(readline,200,src))
        {
                ptr=realloc(ptr,(count+1)*sizeof(*ptr));
                strcpy(ptr[count++],readline);
        }
        return ptr;
}
void*write_on_prep(char(*ptr)[200],char*prep)
{
        //char m=m;
        //int headcnt=0;
        FILE*prepi=NULL;
        char*heder=NULL;
        char*macros=NULL;
        char*comment=NULL;
        prepi=fopen(prep,"w");
        for(int i=0;i<count;i++)
        {
                if(heder=strstr(ptr[i],"#include<"))
                {
                        prepi=header(prepi,ptr[i]);

                }
                else if(macros=strstr(ptr[i],"#define"))
                {
                        ptr=macro_rep(ptr,macros);
                }
        }
        for(int i=0;i<count;i++)
        {
                if(comment=strstr(ptr[i],"//"))
                  {
                        char*check=strstr(ptr[i],";");
                        if(!(check>comment))
                        {
                                char*newline=NULL;
                                newline=strrchr(comment,'\n');
                                /*removing single line comment*/
                                memmove(comment,newline,strlen(comment+strlen(newline))+1);
                        }
                  }
                if(comment=strstr(ptr[i],"/*"))
                {

                        int j=i;
                        char*last;
                        while(1)
                        {
                            last=strstr(ptr[j],"*/");
                             if(last!=NULL)
                             {
                                    if(i==j)
                                    {
                                       char*newline=NULL;
                                       newline=strrchr(comment,'\n');/*removing multiline comment in single line*/
                                       memmove(comment,newline,strlen(comment+strlen(newline))+1);
                                    }
                                    break;
                             }
                             j++;
                        }
                        if(j>i)
                        {
                                ptr=remove_line(ptr,i,j);//removing multiline
                                i--;
                        }
                  }
        }
        for(int i=0;i<count;i++)
        {

                if(strstr(ptr[i],"#define"));
                else if(strstr(ptr[i],"#include"));
                else
                  fputs(ptr[i],prepi);

        }

}
void*remove_line(char(*ptr)[200],int i,int j)
{
        int num=i;
        char*last=strstr(ptr[j],"*/");
        last=last+2;
        char*cmp=NULL;
        cmp=ptr[j]+strlen(ptr[j]);
        if(last<cmp)
        {
                memmove(ptr[j],last,strlen(last)+1);
                j--;
        }
        while(num<=j)//removing for multiline
        {
                memmove(ptr+i,ptr+i+1,(count-i-1)*sizeof(*ptr));
                count--;
                num++;
        }
        return ptr;
}
void*header(FILE*prepi,char*header)
{
        char input[300];
        char (*std)[200]=NULL;
        char*lib=NULL;
        if(lib=strstr(header,"stdio.h"))
        {
                FILE*io=NULL;
                io=fopen("/usr/include/stdio.h","r");
                if(io==NULL)
                {
                        printf("stdlib file not opend\n");
                        exit(0);
                }
                while(fgets(input,300,io))
                {

                       std=realloc(std,(store+1)*sizeof(*std));
                       strcpy(std[store++],input);

                }

                fclose(io);
                }
                for(int i=0;i<store;i++)
                {
                        char*comment=NULL;
                        if(comment=strstr(std[i],"//"))
                        {
                                char*check=strstr(std[i],";");//for checking if there is ..//... in printf statemt
                                if(!(check>comment))
                                {
                                        char*newline=NULL;
                                        newline=strrchr(comment,'\n');
                                        /*removing single line comment*/
                                        memmove(comment,newline,strlen(comment+strlen(newline))+1);
                                }
                        }
                        if(comment=strstr(std[i],"/*"))
                        {

                                int j=i;
                                char*last;
                                while(1)
                                {
                                        last=strstr(std[j],"*/");
                                        if(last!=NULL)
                                        {
                                                if(i==j)
                                                {
                                                     char*newline=NULL;
                                                     newline=strrchr(comment,'\n');
                                                     memmove(comment,newline,strlen(comment+strlen(newline))+1);/*removing single line*/
                                                }
                                             break;
                                        }
                                    j++;
                                }
                                if(j>i)
                                {
                                     int num=i;
                                     while(num<=j)
                                        {
                                                char*last=NULL;
                                                memmove(std+i,std+i+1,(store-i-1)*sizeof(*std));

                                                        store--;
                                                        num++;
                                        }
                                      i--;
                                }
                     }
                 }
                 for(int i=0;i<store;i++)
                 {
                    fputs(std[i],prepi);
                 }
        return prepi;
}
void* macro_rep(char(*ptr)[200],char*macro)
{
        int flag=0;
        char macro_name[10];
        char macro_def[10];
        char*word=NULL;
        word=macro;
        word=strtok(word," ");
        while(word)
        {
                   if(flag==1)
                   {
                     strcpy(macro_name,word);//for storing macro name
                   }
                   if(flag==2)
                   {
                     strcpy(macro_def,word);//for storing macro defination
                   }
                   flag++;

                word=strtok(NULL," ");
        }
        macro_def[strlen(macro_def)-1]='\0';
        char*p=NULL;
        long int lold=strlen(macro_name);
        long int lnew=strlen(macro_def);
        for(int i=0;i<count;i++)
        {
                while((p=strstr(ptr[i],macro_name))!=NULL)
                {
                        memmove(p+lnew,p+lold,strlen(p+lold)+1);
                        strncpy(p,macro_def,lnew);//replacing macro_name  with macro_def
                        p=p+lnew;
                }
        }
        return ptr;
}


