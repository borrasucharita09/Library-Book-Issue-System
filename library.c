#include <stdio.h>
#include <string.h>

struct library
{
    int Book_ID;
    char Book_Title[20];
    int Quantity;
    char availability[10];
    int available;
    int issued;
};


void Display_Books(struct library l[],int n)
{
    int i=0;

    printf("******** All the Books details ********\n");

    for(i=0;i<n;i++)
    {
        printf("Display the details of %d\n",i+1);
        printf("Book ID: %d\n",l[i].Book_ID);
        printf("Total quantity of the Book: %d\n",l[i].Quantity);
        printf("Book_Title: %s\n",l[i].Book_Title);
        printf("Availability: %s\n",l[i].availability);
        printf("Available number of Books: %d\n",l[i].available);
        printf("Issued Books: %d\n",l[i].issued);
        printf("\n");
    }
}


void Search_Books(struct library l[],int n)
{
    int Book_ID,i,found=0;

    printf("Enter the Book ID: ");
    scanf("%d",&Book_ID);

    for(i=0;i<n;i++)
    {
        if(Book_ID==l[i].Book_ID)
        {
            found=1;

            printf("Book with this Book ID is found\n\n");
            printf("Book ID: %d\n",l[i].Book_ID);
            printf("Book Title: %s\n",l[i].Book_Title);
            printf("Total Quantity of Books: %d\n",l[i].Quantity);
            printf("Available Books: %d\n",l[i].available);
            printf("Issued Books: %d\n",l[i].issued);

            break;
        }
    }

    if(found==0)
    {
        printf("Book ID is not found\n");
    }
}


void Issue_Book(struct library l[],int n)
{
    int Book_ID,i=0,found=0;

    printf("Enter Book ID to be issued: ");
    scanf("%d",&Book_ID);

    for(i=0;i<n;i++)
    {
        if(l[i].Book_ID==Book_ID)
        {
            found=1;

            if(strcmp(l[i].availability,"yes")==0 && l[i].available>0)
            {
                l[i].available--;
                l[i].issued++;

                if(l[i].available==0)
                {
                    strcpy(l[i].availability,"no");
                }

                printf("Book is issued successfully!\n");
                printf("Book Title: %s\n",l[i].Book_Title);
                printf("Available Books: %d\n",l[i].available);
            }

            else
            {
                printf("Book is not available\n");
            }

            break;
        }
    }

    if(!found)
    {
        printf("Book not found\n");
    }
}


void Return_Book(struct library l[],int n)
{
    int Book_ID,found=0,i;
    int days,overdue_days,fine;

    printf("Enter the Book ID to return: ");
    scanf("%d",&Book_ID);

    for(i=0;i<n;i++)
    {
        if(Book_ID==l[i].Book_ID)
        {
            found=1;

            if(l[i].issued>0)
            {
                printf("Enter the number of days the book was kept: ");
                scanf("%d",&days);

                if(days<0)
                {
                    printf("Invalid number of days!\n");
                    break;
                }

                l[i].issued--;
                l[i].available++;

                strcpy(l[i].availability,"yes");

                printf("\nBook returned successfully!\n");

                if(days>14)
                {
                    overdue_days=days-14;
                    fine=overdue_days*5;

                    printf("\n***** OVERDUE DETAILS *****\n");
                    printf("Book Title: %s\n",l[i].Book_Title);
                    printf("Days kept: %d\n",days);
                    printf("Overdue days: %d\n",overdue_days);
                    printf("Fine per day: Rs.5\n");
                    printf("Total Fine: Rs.%d\n",fine);
                }

                else
                {
                    printf("Book returned within the due date.\n");
                    printf("No overdue fine!\n");
                }

                printf("Available Books: %d\n",l[i].available);
            }

            else
            {
                printf("All books are already in library!\n");
            }

            break;
        }
    }

    if(found==0)
    {
        printf("Book ID is not found\n");
    }
}


int main()
{
    int i=0,n,choice=0;

    printf("Enter number n: ");
    scanf("%d",&n);

    while(n<=0)
    {
        printf("Invalid number of Books!\n");
        printf("Enter a valid number: ");
        scanf("%d",&n);
    }

    struct library l[n];

    for(i=0;i<n;i++)
    {
        int j,duplicate;

        printf("\nEnter the details of book %d\n",i+1);

        printf("Enter the Book ID: ");
        scanf("%d",&l[i].Book_ID);

        if(l[i].Book_ID<=0)
        {
            printf("Invalid Book ID\n");
            return 0;
        }

        while(1)
        {
            duplicate=0;

            for(j=0;j<i;j++)
            {
                if(l[i].Book_ID==l[j].Book_ID)
                {
                    duplicate=1;
                    break;
                }
            }

            if(duplicate==1)
            {
                printf("Book ID already exists! Enter another ID: ");
                scanf("%d",&l[i].Book_ID);

                if(l[i].Book_ID<=0)
                {
                    printf("Invalid Book ID\n");
                    return 0;
                }

                continue;
            }

            else
            {
                break;
            }
        }

        printf("Enter total quantity of the Books: ");
        scanf("%d",&l[i].Quantity);

        if(l[i].Quantity<=0)
        {
            printf("Invalid total Quantity!\n");
            return 0;
        }

        getchar();

        printf("Enter the Book Title: ");
        fgets(l[i].Book_Title,sizeof(l[i].Book_Title),stdin);

        l[i].Book_Title[strcspn(l[i].Book_Title,"\n")]='\0';

        printf("Check the availability (yes/no): ");
        scanf("%9s",l[i].availability);

        if(strcmp(l[i].availability,"yes")==0)
        {
            printf("Enter number of books available: ");
            scanf("%d",&l[i].available);
        }

        else if(strcmp(l[i].availability,"no")==0)
        {
            l[i].available=0;
        }

        else
        {
            printf("Invalid availability!\n");
            return 0;
        }

        if(l[i].available<0 || l[i].available>l[i].Quantity)
        {
            printf("Invalid available quantity!\n");
            return 0;
        }

        if(l[i].available==0)
        {
            strcpy(l[i].availability,"no");
        }

        else
        {
            strcpy(l[i].availability,"yes");
        }

        l[i].issued=l[i].Quantity-l[i].available;

        printf("\n");
    }


    while(choice!=5)
    {
        printf("\n====== LIBRARY MANAGEMENT SYSTEM ======\n");

        printf("1. Display all the books\n");
        printf("2. Search for a Book\n");
        printf("3. Issue a Book\n");
        printf("4. Return a Book\n");
        printf("5. Exit\n\n");

        printf("Enter a choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                Display_Books(l,n);
                break;

            case 2:
                Search_Books(l,n);
                break;

            case 3:
                Issue_Book(l,n);
                break;

            case 4:
                Return_Book(l,n);
                break;

            case 5:
                printf("Exiting Library Management System!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}