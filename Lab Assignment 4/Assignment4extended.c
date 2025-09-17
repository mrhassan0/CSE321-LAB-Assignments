#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 5
#define MAX_RESOURCES 5
#define MAX_NAME_LEN 20

typedef enum{
 READ=1 , WRITE=2 , EXECUTE=4
}Permission;

typedef struct{ char name[MAX_NAME_LEN]; }User;
typedef struct{ char name[MAX_NAME_LEN]; }Resource;

typedef struct{
 char username[MAX_NAME_LEN]; 
 int permissions;
}ACLEntry;

typedef struct{
 Resource resource;
 ACLEntry entries[MAX_USERS];
 int aclCount;
}ACLControlledResource;

typedef struct{
 char resourceName[MAX_NAME_LEN];
 int permissions;
}Capability;

typedef struct{
 User user;
 Capability caps[MAX_RESOURCES];
 int capCount;
}CapabilityUser;

void printPermissions(int p){
 int f=1;
 if(p&READ){printf("%sREAD",f?"":"+" ); f=0;}
 if(p&WRITE){printf("%sWRITE",f?"":"+" ); f=0;}
 if(p&EXECUTE){printf("%sEXECUTE",f?"":"+" );}
}

int hasPermission(int a,int b){ return (a&b)==b; }

void checkACLAccess(ACLControlledResource *r,const char *u,int p){
 for(int i=0;i<r->aclCount;i++){
   if(strcmp(r->entries[i].username,u)==0){
     printf("ACL Check: User %s requests ",u);
     printPermissions(p);
     if(hasPermission(r->entries[i].permissions,p)){
        printf(" on %s: Access GRANTED\n",r->resource.name);
     } else {
        printf(" on %s: Access DENIED\n",r->resource.name);
     }
     return;
   }
 }
 printf("ACL Check: User %s has NO entry for resource %s: Access DENIED\n",u,r->resource.name);
}

void checkCapabilityAccess(CapabilityUser *u,const char *rnm,int p){
 for(int i=0;i<u->capCount;i++){
   if(strcmp(u->caps[i].resourceName,rnm)==0){
     printf("Capability Check: User %s requests ",u->user.name);
     printPermissions(p);
     if(hasPermission(u->caps[i].permissions,p)){
        printf(" on %s: Access GRANTED\n",rnm);
     } else {
        printf(" on %s: Access DENIED\n",rnm);
     }
     return;
   }
 }
 printf("Capability Check: User %s has NO capability for File2: Access DENIED\n",u->user.name);
}

int main(){
 User us[MAX_USERS]={{"Alice"},{"Bob"},{"Charlie"},{"David"},{"Eve"}};
 Resource rs[MAX_RESOURCES]={{"File1"},{"File2"},{"File3"},{"File4"},{"File5"}};

 ACLControlledResource f1; f1.resource=rs[0]; f1.aclCount=2;
 strcpy(f1.entries[0].username,"Alice");  f1.entries[0].permissions=READ|WRITE;
 strcpy(f1.entries[1].username,"Bob");    f1.entries[1].permissions=READ;

 ACLControlledResource f2; f2.resource=rs[1]; f2.aclCount=1;
 strcpy(f2.entries[0].username,"Charlie"); f2.entries[0].permissions=READ|EXECUTE;

 ACLControlledResource f3; f3.resource=rs[2]; f3.aclCount=1;
 strcpy(f3.entries[0].username,"David"); f3.entries[0].permissions=WRITE;

 ACLControlledResource f4; f4.resource=rs[3]; f4.aclCount=1;
 strcpy(f4.entries[0].username,"Eve"); f4.entries[0].permissions=READ|EXECUTE;

 ACLControlledResource f5; f5.resource=rs[4]; f5.aclCount=1;
 strcpy(f5.entries[0].username,"David"); f5.entries[0].permissions=WRITE;

 CapabilityUser cu1,cu2,cu3,cu4,cu5;

 cu1.user=us[0]; cu1.capCount=2;
 strcpy(cu1.caps[0].resourceName,"File1"); cu1.caps[0].permissions=READ|WRITE;
 strcpy(cu1.caps[1].resourceName,"File5"); cu1.caps[1].permissions=EXECUTE;

 cu2.user=us[1]; cu2.capCount=1;
 strcpy(cu2.caps[0].resourceName,"File1"); cu2.caps[0].permissions=READ;

 cu3.user=us[2]; cu3.capCount=2;
 strcpy(cu3.caps[0].resourceName,"File2"); cu3.caps[0].permissions=READ|EXECUTE;
 strcpy(cu3.caps[1].resourceName,"File5"); cu3.caps[1].permissions=WRITE;

 cu4.user=us[3]; cu4.capCount=1;
 strcpy(cu4.caps[0].resourceName,"File3"); cu4.caps[0].permissions=WRITE;

 cu5.user=us[4]; cu5.capCount=1;
 strcpy(cu5.caps[0].resourceName,"File4"); cu5.caps[0].permissions=READ|EXECUTE;

 checkACLAccess(&f1,"Alice",READ);
 checkACLAccess(&f1,"Bob",WRITE);
 checkACLAccess(&f1,"Charlie",READ);

 checkCapabilityAccess(&cu1,"File1",WRITE);
 checkCapabilityAccess(&cu2,"File1",WRITE);
 checkCapabilityAccess(&cu3,"File2",READ);

 checkACLAccess(&f2,"Charlie",EXECUTE);
 checkACLAccess(&f4,"Eve",EXECUTE);
 checkACLAccess(&f5,"David",WRITE);
 checkACLAccess(&f3,"Bob",READ);
 checkACLAccess(&f5,"Alice",EXECUTE);
 checkACLAccess(&f4,"Charlie",WRITE);

 checkCapabilityAccess(&cu3,"File2",EXECUTE);
 checkCapabilityAccess(&cu5,"File4",READ);
 checkCapabilityAccess(&cu4,"File3",WRITE);
 checkCapabilityAccess(&cu1,"File5",EXECUTE);
 checkCapabilityAccess(&cu2,"File3",READ);
 checkCapabilityAccess(&cu5,"File1",READ);

 return 0;
}

