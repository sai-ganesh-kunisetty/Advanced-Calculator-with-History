#include<stdio.h>
#include<string.h>
#include<stdlib.h>
int (*v)(int,int);
int add(int a,int b)
{
	return a+b;
}
int sub(int a,int b)
{
	return a-b;
}
int mul(int a,int b)
{
	return a*b;
}
int divd(int a,int b){
	if(b==0){
		printf("Division by Zero, Invalid Expression\n");
		exit(0);
	}
	return a/b;
}
void remove_space(char *p)
{
	int i,j;
	for(i=0;p[i];i++)
	{
		if(p[i]==' ')
		{
			for(j=i;p[j];j++)
				p[j]=p[j+1];
			i--; 
		}
	}
}
int convert_num(char *p,int *i)
{
	int num=0,r=0;
	while(p[*i]>='0' && p[*i]<='9')
	{
		r=p[*i]-'0';
		num=num*10+r;
		(*i)++;
	}
	(*i)--; 
	return num;
}
int eval_simple(int *stack, char *stack_op, int stk_count, int op_count)
{
	int i,j,a,b,r;

	/////////for mul and divd////////////
	for(i=0;i<op_count;i++)
	{
		if(stack_op[i]=='*' || stack_op[i]=='/')
		{
			a=stack[i]; 
			b=stack[i+1];
			if(stack_op[i]=='*'){
				v=mul;
				r=v(a,b);
			}
			else{
				v=divd;	
				r=v(a,b);
			}
			stack[i]=r;
			for(j=i+1;j<stk_count;j++)
				stack[j]=stack[j+1];
			stk_count--;
			for(j=i;j<op_count;j++) 
				stack_op[j]=stack_op[j+1];
			op_count--;

			i--;
		}
	}
	//////for add and sub////////
	for(i=0;i<op_count;i++)
	{
		if(stack_op[i]=='+' || stack_op[i]=='-')
		{
			a=stack[i]; 
			b=stack[i+1];
			if(stack_op[i]=='+'){
				v=add;
				r=v(a,b);
			}
			else{
				v=sub;	
				r=v(a,b);
			}
			stack[i]=r;

			for(j=i+1;j<stk_count;j++) 
				stack[j]=stack[j+1];
			stk_count--;

			for(j=i;j<op_count;j++) 
				stack_op[j]=stack_op[j+1];
			op_count--;

			i--;
		}
	}

	return stack[0];
}

int operation(char *p)
{
	int stack[100], stack1[100];
	char stack_op[100];
	int i,j,k,stk_count,op_count,r,a,b;
	remove_space(p);
	FILE *fp;
	fp=fopen("calc_history.txt","a+");
	if(fp==0)
	{
		printf("file error\n");
		return 0;
	}
	fprintf(fp,"%s",p);
	while(strchr(p,'('))
	{
		int start=-1,end=-1;
		for(i=0;p[i];i++)
		{
			if(p[i]=='(') 
				start=i; 
			else if(p[i]==')') 
			{
				end=i;
				break; 
			}
		}
		/////for brackets////
		char temp[100];
		int k2=0;
		for(i=start+1;i<end;i++) 
			temp[k2++]=p[i];//store values in brackets
		temp[k2]='\0';

		stk_count=0;
		op_count=0;
		for(i=0; temp[i]; i++)
		{
			if(temp[i]>='0' && temp[i]<='9') 
				stack[stk_count++]=convert_num(temp,&i);
			else if(temp[i]=='+'||temp[i]=='-'||temp[i]=='*'||temp[i]=='/') 
				stack_op[op_count++]=temp[i];
		}
		stack_op[op_count]='\0';
		r = eval_simple(stack, stack_op, stk_count, op_count);
		////store result into single expression
		char new_expr[256];
		k2=0;
		for(i=0;i<start;i++) 
			new_expr[k2++]=p[i];
		char numstr[20];
		sprintf(numstr,"%d",r);
		for(i=0;numstr[i];i++) 
			new_expr[k2++]=numstr[i];
		for(i=end+1;p[i];i++) 
			new_expr[k2++]=p[i];
		new_expr[k2]='\0';
		strcpy(p,new_expr);
	}
	stk_count=0; op_count=0;
	for(i=0;p[i];i++)
	{
		if(p[i]>='0' && p[i]<='9') 
			stack[stk_count++]=convert_num(p,&i);
		else if(p[i]=='+'||p[i]=='-'||p[i]=='*'||p[i]=='/') 
			stack_op[op_count++]=p[i];
	}
	stack_op[op_count]='\0';
	r=eval_simple(stack, stack_op, stk_count, op_count);
	fprintf(fp," =%d\n",r);
	fclose(fp);
	return r;
}
void history()
{
	FILE *fp;
	fp=fopen("calc_history.txt","r");
	if(fp==0)
	{
		printf("file is not open\n");
		return;
	}
	char ch;
	while((ch=fgetc(fp))!=EOF)
		printf("%c",ch);
}
int main()
{
	char p[256];
	int result=0;
	printf("entr the expression\n");
	scanf("%[^\n]",p);
	int i,c=0;
	for(i=0;p[i];i++)
	{
		if(p[i]=='+' || p[i]=='-' || p[i]=='*' || p[i]=='/' || p[i]==' ')
			;
		else if(p[i]>='0' && p[i]<='9')
			;
		else if(p[i]=='(')
			c++;
		else if(p[i]==')')
			c--;
		else
		{
			printf("Invalid Expression\n");
			return 0;
		}
	}
	if(c!=0)
	{
		printf("Invalid Expreion\n");
		return 0;
	}
	result=operation(p);
	printf("final result is %d\n",result);
	int op;
	printf("enter the option 1)History 2)Exit \n");
	scanf("%d",&op);
	switch(op)
	{
		case 1:history();
		       break;
		case 2:exit(0);
		       break;
	}
	return 0;
}
