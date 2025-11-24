#include<stdio.h>
int main() {
//VARIABLE DECALARATION

char repeat,name[30],course[20];
int mode,roll_number,check_roll_number,ptr_location;
float marks;

//FILE POINTER
FILE *ptr;

//SENTINAL LOOP FOR RUNNING THE PROGRAMME AGAIN
do{

    //MAIN MENU
    printf("============== Student Record Management System =================\n");
    printf("1. Create new record file (w mode)\n");
    printf("2. Display all student records (r mode)\n");
    printf("3. Append new student record (a mode)\n");
    printf("4. Modify existing record (r+ mode)\n");
    printf("5. Recreate and read records (w+ mode)\n");
    printf("6. View and add records (a+ mode)\n");
    printf("7. Exit\n");
    printf("Enter your choice:");
    scanf("%d",&mode);


    //CREATE NEW RECORD FILE AND ENTER DATA
    if (mode == 1){
        printf("\nNOTE-Previous data (if any) will be deleted.\n");//WARNING
        getchar();
        ptr = fopen("students.txt","w");//CREATION OR OPENING OF A NEW FILE NAMED student.txt
        printf("A student database file has been created named 'students.txt'\n");
        printf("Please Enter the following student records : Roll Number,Name,Course,Marks\n");
        printf("Enter the roll number of the student\n");
        scanf("%d",&roll_number);
        printf("Enter the name of the student(firstname_lastname)\n");
        scanf("%s",&name);
        printf("Enter the course of the student\n");
        scanf("%s",&course);
        printf("Enter the marks of the student\n");
        scanf("%f",&marks);
        fprintf(ptr,"%d %s %s %f",roll_number,name,course,marks);//WRITES THE DATA TO THE FILE
        fclose(ptr);//CLOSING OF THE FILE
    }

    //DISPLAY ALL RECORDS
    else if (mode == 2){
        ptr = fopen("students.txt","r");//OPENING OF A FILE IN READING MODE
        if(ptr==NULL){//CONDITION IF FILE DOESNOT EXIST
            printf("No data found. Please create file first");
        }
        else{
            //PRINTING OF THE DATA
            printf("\n\nSTUDENT RECORDS\n");
            printf("Roll_Number-------+------Name------+------Course------+------Marks\n");
            while(fscanf(ptr,"%d %s %s %f",&roll_number,&name,&course,&marks)!=EOF){
                printf("%d------+------%s------+------%s------+------%f\n",roll_number,name,course,marks);
            }
            
        }
        fclose(ptr);//FILE CLOSED
    }

    //ADD NEW RECORDS
    else if (mode == 3){
        ptr = fopen("students.txt","a");//OPENING OF THE FILE IN APPEND MODE
        printf("Please Enter the following student records : Roll Number,Name,Course,Marks\n");
        printf("Enter the roll number of the student\n");
        scanf("%d",&roll_number);
        printf("Enter the name of the student(firstname_lastname)\n");
        scanf("%s",&name);
        printf("Enter the course of the student\n");
        scanf("%s",&course);
        printf("Enter the marks of the student\n");
        scanf("%f",&marks);
        fprintf(ptr,"\n%d %s %s %f",roll_number,name,course,marks);//ADDING DATA TO THE FILE
        fclose(ptr);
        printf("Record appended successfully");
    }

    //MODIFY EXISTING RECORDS
    else if (mode ==4){
        //LOCAL TEMPORARY VAIBLES
        int find,check_ptr_location=999;

        ptr = fopen("students.txt","r+");//OPENING OF A FILE IN R+(READING + WRITING)
        printf("Enter the roll number of the student whose data you want to edit");
        scanf("%d",&check_roll_number);
        while(1){

            //FINDING THE DATA OF THE STUDENT WHOSE ROLL NUMBER IS ENTERED
            ptr_location = ftell(ptr);//GIVES THE LOCATION OF THE POINTER AND STORES IT INTO ptr_location
            fscanf(ptr,"%d %s %s %f",&roll_number,&name,&course,&marks);

            if (check_roll_number==roll_number){// WHETHER THE ROLL NUMBER ENTERED MATCHES THE ROLL NUMBER IN THE FILE
                printf("Please enter the updated data of the student");
                printf("Please update the following student records : Course,Marks\n");
                printf("Enter the course of the student\n");
                scanf("%s",&course);
                printf("Enter the marks of the student\n");
                scanf("%f",&marks);
                fseek(ptr,ptr_location,SEEK_SET);//BRINGS THE FILE POINTER TO ptr_location DISTANCE AWAY FROM THE START OF THE PROGRAM
                fprintf(ptr,"\n%d %s %s %f",roll_number,name,course,marks);
                find = 1;
                fclose(ptr);
                break;
            }
            else{
                find = 0;
                if(check_ptr_location==ptr_location){//CONDITION TO CHECK THE FILE POINTER IS ON THE SAME LOCATION AS THE LAST
                    break;
                }
                check_ptr_location = ptr_location;
            }
        }
        if(find==0){
            printf("No data found.Please Enter a correct roll number");
        }
    }

    //RECREATE AND READ DATA
    else if (mode ==5){
        ptr = fopen("students.txt","w+");//OPENS THE FILE FOR WRITE + READ
        printf("Please Enter the following student records : Roll Number,Name,Course,Marks\n");
        printf("Enter the roll number of the student\n");
        scanf("%d",&roll_number);
        printf("Enter the name of the student(firstname_lastname)\n");
        scanf("%s",&name);
        printf("Enter the course of the student\n");
        scanf("%s",&course);
        printf("Enter the marks of the student\n");
        scanf("%f",&marks);
        fprintf(ptr,"\n%d %s %s %f",roll_number,name,course,marks);
        rewind(ptr);//BRINGS THE FILE POINTER TO THE START 
        printf("\n\nSTUDENT RECORDS\n");
        printf("Roll_Number-------+------Name------+------Course------+------Marks\n");
        while(fscanf(ptr,"%d %s %s %f",&roll_number,&name,&course,&marks)!=EOF){//CONDITION TRUE UNTIL POINTER REACHES THE END OF FILE
            printf("%d------+------%s------+------%s------+------%f\n",roll_number,name,course,marks);
        }
        fclose(ptr);//CLOSES THE FILE

    }

    //VIEW AND ADD RECORDS
    else if (mode ==6){
        ptr = fopen("students.txt","a+");//OPENS THE FILE FOR APPEND + READ
        printf("\n\nSTUDENT RECORDS\n");
        printf("Roll_Number-------+------Name------+------Course------+------Marks\n");
        while(fscanf(ptr,"%d %s %s %f",&roll_number,&name,&course,&marks)!=EOF){
            printf("%d------+------%s------+------%s------+------%f\n",roll_number,name,course,marks);//DISPLAYS THE DATA
        }
        printf("Please Enter the following student records : Roll Number,Name,Course,Marks\n");
        printf("Enter the roll number of the student\n");
        scanf("%d",&roll_number);
        printf("Enter the name of the student(firstname_lastname)\n");
        scanf("%s",&name);
        printf("Enter the course of the student\n");
        scanf("%s",&course);
        printf("Enter the marks of the student\n");
        scanf("%f",&marks);
        fprintf(ptr,"\n%d %s %s %f",roll_number,name,course,marks);
        fclose(ptr);
        printf("Record appended successfully");//DATA ADD SUCCESS
        rewind(ptr);//BRINGS THE FILE POINTER TO THE START OF THE FILE
        while(fscanf(ptr,"%d %s %s %f",&roll_number,&name,&course,&marks)!=EOF){//CONDITION TRUE UNTIL POINTER REACHES END OF FILE
            printf("%d------+------%s------+------%s------+------%f\n",roll_number,name,course,marks);
        }
        fclose(ptr);//FILE CLOSED
    }

    //EXIT
    else if (mode ==7){
        break;
    }

    //WRONG MODE SELECTED
    else{
        printf("Please enter the serial number of the mode you want to choose");
    }

    //RUNNING THE PROGRAMME AGAIN
    getchar();//THIS IS TO REMOVE THE BUFFER
    printf("\n\nDo you want to repeat to go to the main menu(y/n)");//WHETHER TO REPEAT OR NOT
    repeat = getchar();
}while(repeat == 'y');
    return 0;
}