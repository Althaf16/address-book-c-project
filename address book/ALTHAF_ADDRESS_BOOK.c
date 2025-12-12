/*
NAME : MUSTFAFA ALTHAF AZEEZ
DESCRIPTION : project for adress book using comma separated values(CSV)
DATE 25/09/2024
*/
#include<stdio.h>
#include<stdio_ext.h>
#include<string.h>
struct database 
{
	char name[30];
	char mobile[12];
	char email[30];
	char address[50];
};
void add_data();
void print_data();
void search_data();
void edit_data();
void delete_data();
void copy();
int name_validation();
int mobile_validation();
int email_validation();
int search_validation();
int edit_validation();
int main()
{
	int var=1;
	char ch;
	while(var)
	{
		int opt=0;
		label :
			printf("\033[33m1.ADD DATA\n2.PRINT DATA\n3.SEARCH DATA\n4.EDIT DATA\n5.DELETE DATA\n6.EXIT\033[0m\n");
			printf("\033[33mENTER THE CHOICE : \033[0m");
			scanf("%d",&opt);
			printf("\n");
			switch(opt)
			{
				case 1 : 
					add_data();
					break;
				case 2 :
					print_data();
					break;
				case 3 :
						search_data();
					break;
				case 4 :
					edit_data();
					break;
				case 5 :
					delete_data();
					break;
				case 6 :
					var=0;
					break;	
				default :
					printf("\033[31mENTER CORRECT OPTION!!! \033[0m\n");
					printf("\n");
			}
			if(var)
			{
				__fpurge(stdin);//here it clears the buffer
				printf("\033[34mDO YOU WANT TO CONTINUE (Y/N) : \033[0m");
				scanf(" %c",&ch);
				if(ch== 'y' || ch=='Y')
				{
					goto label;
				}
				else 
				{
					var=0;
				}
			}
	}	
}
void add_data()//function add data
{		
	struct database s;
	int count=0,i=0;
	char new_name[30];
	FILE *fdata=fopen("file1.csv","r");
	if(fdata==NULL)//checks if the file is empty
	{
		printf("\n");
		printf("\033[31mCOULD NOT OPEN THE FILE \033[0m\n");
		return;
	}
	FILE *ftemp=fopen("temp.csv","w");
	fscanf(fdata,"%d\n",&count);//scans the file fdata
	fprintf(ftemp,"%d\n",count+1);
	for(i=0;i<count;i++)
	{
		fscanf(fdata," %[^,],%[^,],%[^,],%[^\n]",s.name,s.mobile,s.email,s.address);
		fprintf(ftemp,"%s,%s,%s,%s\n",s.name,s.mobile,s.email,s.address);//here it prints the data to the file ftemp
	}
	printf("\033[33mENTER THE DETAILS : \033[0m\n");
	label1 :
		printf("\033[33mNAME : \033[0m");
		scanf(" %[^\n]",new_name);
		if(!(name_validation(new_name)))//here name validation is called
		{
			printf("\n");
			printf("\033[31mENTER ONLY THE ALPHABETS!!!\033[0m\n");
			printf("\n");
			goto label1;
		}	
		strcpy(s.name,new_name);//copies the name to the structure name
	label2 :
		char new_mobile[13];
		printf("\033[33mMOBILE NO : \033[0m");
		scanf(" %[^\n]",new_mobile);
		if(!(mobile_validation(new_mobile,count)))//function is used for mobile validation
		{
			goto label2;
		}
		strcpy(s.mobile,new_mobile);
	label3 :
		printf("\033[33mEMAIL ID : \033[0m");
		char new_email[30];
		scanf(" %[^\n]",new_email);
		if(!(email_validation(new_email,count)))//here function is used for email validation
		{
			goto label3;
		}
		strcpy(s.email,new_email);
		printf("\033[33mADDRESS : \033[0m");
		scanf(" %[^\n]",s.address);
		fprintf(ftemp,"%s,%s,%s,%s",s.name,s.mobile,s.email,s.address);//print the addrress in the ftemp file 
		fclose(fdata);//close fdata file
		fclose(ftemp);//close ftemp file 
		fdata=fopen("file1.csv","w");//open fdata file in writting mode
		ftemp=fopen("temp.csv","r");//open ftemp file in reading mode
		copy(fdata,ftemp);//function for copying files
		fclose(fdata);
		fclose(ftemp);
		printf("\n");	
}
void edit_data()
{
	struct database s;
	char new_name[30],ch;
	int count,ret=0,i=0,num=0,flag=0;
	FILE *fdata=fopen("file1.csv","r");
	if(fdata==NULL)
	{
		printf("\n");
		printf("\033[31mCOULD NOT OPEN THE FILE!!\033[0m\n");
		return;
	}
	FILE *ftemp=fopen("temp.csv","w");
	fscanf(fdata,"%d\n",&count);
	fprintf(ftemp,"%d\n",count);
	printf("\033[33mENTER THE NAME : \033[0m");
       	scanf(" %[^\n]",new_name);
	printf("\n");
	ret = edit_validation(new_name);
	if(ret)
	{
		if(ret>1)
		{
			char new_mobile[13];
			printf("\033[33mENTER THE MOBILE NO : \033[0m");
			scanf(" %[^\n]",new_mobile);
			printf("\n");
			for(i=0;i<count;i++)
			{
				fscanf(fdata," %[^,],%[^,],%[^,],%[^\n]",s.name,s.mobile,s.email,s.address);
				if((strcmp(s.name,new_name)==0) && (strcmp(s.mobile,new_mobile))==0)//checks if the entered data is true
				{
					flag=1;
					printf("\033[33m1.NAME \n2.MOBILE NO\n3.EMAIL\n4.ADDRESS\033[0m\n");
					printf("\033[33mENTER THE OPTION YOU WANT TO CHANGE : \033[33m");
					scanf("%d",&num);
					printf("\n");
					switch(num)
					{
						case 1 :
							label1 :
								char n[30];
								printf("\033[33mENTER THE NEW NAME : \033[0m");
								scanf(" %[^\n]",n);
								if(!(name_validation(n)))//goes for name validation
								{
									printf("\n");
									printf("\033[31mENTER ONLY THE ALPHABETS!!!\033[0m\n");
									printf("\n");
									goto label1;
								}	
								strcpy(s.name,n);
								break;
						case 2 :
							label2 :									
								char m[12];
								printf("\033[33mENTER THE NEW MOBILE NO : \033[0m");
								scanf(" %[^\n]",m);
								if(!(mobile_validation(m,count)))//goes for mobile no validation
								{
									goto label2;
								}
								strcpy(s.mobile,m);
								break;
						case 3 :	
							label3 :
								char e[30];
								printf("\033[33m\033[33mENTER THE NEW EMAIL : \033[0m");
								scanf(" %[^\n]",e);
								if(!(email_validation(e,count)))//goes for email validation
								{
									goto label3;
								}
								strcpy(s.email,e);
								break;
						case 4 :
							char a[30];
							printf("\033[33mENTER THE NEW ADDRESS : \033[0m");
							scanf(" %[^\n]",a);
							strcpy(s.address,a);
							break;					
						default :
							printf("\033[31mENTER THE CORRECT OPTION!!! \033[0m\n");	
							flag=0;
							printf("\n");
					}	
				}
				fprintf(ftemp,"%s,%s,%s,%s\n",s.name,s.mobile,s.email,s.address);
			}
		}
		else
		{
			for(i=0;i<count;i++)
			{
				fscanf(fdata," %[^,],%[^,],%[^,],%[^\n]",s.name,s.mobile,s.email,s.address);
				if((strcmp(s.name,new_name)==0))//checks if the entered data is true
				{
					flag=1;
					printf("\033[33m1.NAME \n2.MOBILE NO\n3.EMAIL\n4.ADDRESS\033[0m\n");
					printf("\033[33mENTER THE OPTION YOU WANT TO CHANGE : \033[33m");
					scanf("%d",&num);
					printf("\n");
					switch(num)
					{
						case 1 :
							label11 :
								char n[30];
								printf("\033[33mENTER THE NEW NAME : \033[0m");
								scanf(" %[^\n]",n);
								if(!(name_validation(n)))//goes for name validation
								{
									printf("\n");
									printf("\033[31mENTER ONLY THE ALPHABETS!!!\033[0m\n");
									printf("\n");
									goto label11;
								}	
								strcpy(s.name,n);
								break;
						case 2 :
							label22 :									
								char m[12];
								printf("\033[33mENTER THE NEW MOBILE NO : \033[0m");
								scanf(" %[^\n]",m);
								if(!(mobile_validation(m,count)))//goes for mobile no validation
								{
									goto label22;
								}
								strcpy(s.mobile,m);
								break;
						case 3 :	
							label33 :
								char e[30];
								printf("\033[33m\033[33mENTER THE NEW EMAIL : \033[0m");
								scanf(" %[^\n]",e);
								if(!(email_validation(e,count)))//goes for email validation
								{
									goto label33;
								}
								strcpy(s.email,e);
								break;
						case 4 :
							char a[30];
							printf("\033[33mENTER THE NEW ADDRESS : \033[0m");
							scanf(" %[^\n]",a);
							strcpy(s.address,a);
							break;					
						default :
							printf("\033[31mENTER THE CORRECT OPTION!!! \033[0m\n");	
							flag=0;
							printf("\n");
					}	
				}
				fprintf(ftemp,"%s,%s,%s,%s\n",s.name,s.mobile,s.email,s.address);
			}
		}
	}
	else
	{
		flag=0;	
	}
	fclose(fdata);
	fclose(ftemp);
	if(flag)
	{
		fdata=fopen("file1.csv","w");
		ftemp=fopen("temp.csv","r");
		copy(fdata,ftemp);
		fclose(ftemp);
		fclose(fdata);
		printf("\033[31m------------------------------------------------------------------------------------------------------------------------------------------------------------\033[0m\n");
		printf("\033[32mSUCCESSFULLY EDITED!!!\n\033[0m");
		printf("\033[31m------------------------------------------------------------------------------------------------------------------------------------------------------------\033[0m\n");
	}
	else
	{
		printf("\n");
		printf("\033[31mENTERED WRONG DETAIL!!!\033[0m\n");
	}
	printf("\n");
}
void print_data()
{
	struct database s;
	FILE *fdata=fopen("file1.csv","r");
	int count,i=0;
	fscanf(fdata,"%d\n",&count);//scans the file 
	if(count!=0)
	{
		for(i=0;i<count;i++)
		{	
			printf("\033[31m------------------------------------------------------------------------------------------------------------------------------------------------------------\033[0m\n");
			fscanf(fdata," %[^,],%[^,],%[^,],%[^\n]",s.name,s.mobile,s.email,s.address);
			printf("\033[32mNAME : %s\nMOBILE NO : %s\nEMAIL ID : %s\nADDRESS : %s\n\033[0m",s.name,s.mobile,s.email,s.address);//prints all data
			printf("\033[31m------------------------------------------------------------------------------------------------------------------------------------------------------------\033[0m\n");
		}
	}
	else
	{
		printf("\033[31mNO DETAILS FOUND!!!\033[0m\n");
	}
	fclose(fdata);
	printf("\n");
}
void search_data()
{
	struct database s;
	FILE *fdata=fopen("file1.csv","r");
	char new_name[30];
	int j=0,count=0;
	fscanf(fdata,"%d\n",&count);
	printf("\033[33mENTER THE NAME : \033[0m");
	scanf(" %[^\n]",new_name);
	j=search_validation(new_name,j);//goes for search validation function
	int flag=0,i=0;
	if(j==1)
	{
		for(i=0;i<count;i++)
		{
			fscanf(fdata," %[^,],%[^,],%[^,],%[^\n]",s.name,s.mobile,s.email,s.address);
			if((strcmp(s.name,new_name))==0)//compares the name
			{
				flag=1;
				printf("\033[31m------------------------------------------------------------------------------------------------------------------------------------------------------------\033[0m\n");
				printf("\033[32mNAME : %s\nMOBILE NO : %s\nEMAIL ID : %s\nADDRESS : %s\033[0m\n",s.name,s.mobile,s.email,s.address);
			}
		}
	}	
	else if(j>1)//if there are multiple same names
	{
		char new_mobile[13];
		printf("\033[33mENTER THE MOBILE NO : \033[0m");
		scanf(" %[^\n]",new_mobile);
		printf("\n");	
		for(i=0;i<count;i++)
		{
			fscanf(fdata," %[^,],%[^,],%[^,],%[^\n]",s.name,s.mobile,s.email,s.address);
			if((strcmp(s.mobile,new_mobile))==0 && (strcmp(s.name,new_name))==0)//compares name and mobile number
			{
				flag=1;
				printf("\033[31m------------------------------------------------------------------------------------------------------------------------------------------------------------\033[0m\n");
				printf("\033[32mNAME : %s\nMOBILE NO : %s\nEMAIL ID : %s\nADDRESS : %s\033[0m\n",s.name,s.mobile,s.email,s.address);
			}
		}
	}
	if(flag)
	{
	 	printf("\033[31m------------------------------------------------------------------------------------------------------------------------------------------------------------\033[0m\n");
		printf("\033[32mSEARCH SUCCESSFULL!!\033[0m\n");
	}
	else
	{
		printf("\n\033[31mENTERED WRONG DETAIL !!!\033[0m\n");
	}			
	fclose(fdata);
	printf("\n");
}
void delete_data()
{
	struct database s;
	char new_name[30];
	int count,j=0,i=0,flag=0;
	FILE *fdata=fopen("file1.csv","r");
	if(fdata==NULL)
	{
		printf("\033[31mCOULD NOT OPEN THE FILE!!! \033[0m\n");
		printf("\n");
		return;
	}
	FILE *ftemp=fopen("temp.csv","w");
	fscanf(fdata,"%d\n",&count);
	fprintf(ftemp,"%d\n",count-1);//here count is redused for deleting or decresing the count
label :
	printf("\033[33mENTER THE NAME : \033[0m");
     	scanf(" %[^\n]",new_name);
	printf("\n");
	j=search_validation(new_name,j);//goes for search validation
	if(j==1)
	{
		for(i=0;i<count;i++)
		{
			fscanf(fdata," %[^,],%[^,],%[^,],%[^\n]",s.name,s.mobile,s.email,s.address);
			if((strcmp(s.name,new_name))==0)
			{
				flag=1;
			}
			else
			{
				fprintf(ftemp,"%s,%s,%s,%s\n",s.name,s.mobile,s.email,s.address);
			}
		}
	}
	else if(j>1)	//if there is multiple names
	{
		char new_mobile[13];
		printf("\033[33mENTER THE MOBILE NO : \033[0m");
		scanf(" %[^\n]",new_mobile);
		printf("\n");
		for(i=0;i<count;i++)
		{
			fscanf(fdata," %[^,],%[^,],%[^,],%[^\n]",s.name,s.mobile,s.email,s.address);
			if((strcmp(new_name,s.name)==0) && (strcmp(new_mobile,s.mobile))==0)
			{
				flag=1;
			}
			else
			{
				fprintf(ftemp,"%s,%s,%s,%s\n",s.name,s.mobile,s.email,s.address);
			}
		}
	}
	fclose(fdata);
	fclose(ftemp);
	if(flag)
	{
		fdata=fopen("file1.csv","w");
		ftemp=fopen("temp.csv","r");
		copy(fdata,ftemp);
		fclose(fdata);
		fclose(ftemp);
		printf("\033[31m------------------------------------------------------------------------------------------------------------------------------------------------------------\033[0m\n");
		printf("\033[32mSUCCESSFULLY DELETED!!\033[0m\n");
		printf("\033[31m------------------------------------------------------------------------------------------------------------------------------------------------------------\033[0m\n");
	}
	else
	{
		printf("\033[31mENTERED WORNG DETAIL!!!\033[0m\n");
	}
	printf("\n");
}
void copy(FILE *fdata, FILE *ftemp)
{
	char ch;
	while((ch=fgetc(ftemp))!=EOF)//copying of data
	{
		fputc(ch,fdata);
	}
}
int name_validation(char new_name[30])//name validation
{
	int i=0;
	while(new_name[i]!='\0')
	{
		if(new_name[i]=='.' || new_name[i]==' ' || new_name[i]>='a' && new_name[i]<='z' || new_name[i]>='A' && new_name[i]<='Z')//checks fr alphabet
		{
			i++;
		}
		else
		{
			return 0;
		}
	}
	return 1;
}
int mobile_validation(char new_mobile[13],int count)//mobile validation
{
	struct database s;
	int i=0;
	FILE *fdata=fopen("file1.csv","r");
	while(new_mobile[i]!='\0')
	{
		if(new_mobile[i]>='0' && new_mobile[i]<='9')//checks for only numbers
		{
			i++;
		}
		else
		{
			printf("\n");
			printf("\033[31mENTER ONLY THE NUMBERS!!\033[0m\n");
			printf("\n");
			return 0;
		}
	}
	if(i!=10)//checks for 10 digits number
	{
		printf("\n");
		printf("\033[31mENTER 10 DIGIT NUMBER ONLY!!\033[0m\n");
		printf("\n");
		return 0;
	}
	for(i=0;i<count;i++)//checks for used mobile number
	{
		fscanf(fdata," %[^,],%[^,],%[^,],%[^\n]",s.name,s.mobile,s.email,s.address);
		if(strcmp(s.mobile,new_mobile)==0)
		{
			printf("\n");
			printf("\033[31mTHE NUMBER IS USED!!!\033[0m\n");
			printf("\n");
			return 0;
		}
	}
	fclose(fdata);
	return 1;
}
int email_validation(char new_email[30],int count)
{
	struct database s;
	FILE *fdata=fopen("file1.csv","r");
	int at_pos=0,dot_pos=0,x=0,i=0;
	for(i=0;i<count-1;i++)
	{
		fscanf(fdata," %[^,],%[^,],%[^,],%[^\n]",s.name,s.mobile,s.email,s.address);
		if(strcmp(s.email,new_email)==0)//checks for whether email is used
		{
			printf("\033[31mTHE MAIL IS USED!!!\n\033[0m");
			printf("\n");
			return 0;
		}
	}
	for(i=0;new_email[i]!='\0';i++)
	{
		if(new_email[i]=='@')
		{
			x=x+1;
			at_pos=i+1;
		}
		else if(new_email[i]=='.' && at_pos!=0)
		{
			dot_pos=i;
			break;
		}
	}
	if(new_email[at_pos]=='.' || at_pos==0 || dot_pos==0 || dot_pos<at_pos || x>1 || new_email[dot_pos-1]=='.' || new_email[dot_pos+1]=='.' || new_email[0]=='@' || new_email[0]=='.' || new_email[at_pos-2]=='.')//checks for repetation of '@' and '.'
	{
		printf("\n");
		printf("\033[31mENTER THE CORRECT EMAIL ID\n\033[0m");
		printf("\n");
		return 0;
	}
	i=at_pos;
	while(i<dot_pos)
	{
		if(new_email[i]>='a' && new_email[i]<='z' || new_email[i]>='A' && new_email[i]<='Z')//checks for only alphabet 
		{
			i++;	
		}
		else
		{
			printf("\n");
			printf("\033[31mENTER THE CORRECT EMAIL!!!\n\033[0m");
			printf("\n");
			return 0;
		}
	}
	fclose(fdata);
	return 1;
}
int search_validation(char new_name[30], int j)//search validation
{
	struct database s;
	FILE *fdata=fopen("file1.csv","r");
	int count=0,i=0,flag=0;
	fscanf(fdata,"%d\n",&count);
	printf("\n");
	for(i=0;i<count;i++)
	{
		fscanf(fdata," %[^,],%[^,],%[^,],%[^\n]",s.name,s.mobile,s.email,s.address);
		if((strcmp(s.name,new_name))==0)//checks for name entered is same as in the file
		{
			flag=1;
			j=j+1;
		}
	}
	fclose(fdata);
	if(flag)
	{
		return j;
	}
	else
	{
		return 0;
	}
}

int edit_validation(char new_name[30])//edit validation
{
	struct database s;
	FILE *fdata=fopen("file1.csv","r");
	int j=0,count=0,i=0;
	fscanf(fdata,"%d\n",&count);
	for(i=0;i<count;i++)
	{
		fscanf(fdata," %[^,],%[^,],%[^,],%[^\n]",s.name,s.mobile,s.email,s.address);
		if((strcmp(s.name,new_name))==0)
		{
			j=j+1;
		}
	}
	return j;
}









