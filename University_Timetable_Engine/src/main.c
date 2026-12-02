#define WIN32_LEAN_AND_MEAN
#define _WIN32_WINNT 0x0600
#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COURSES 200
#define MAX_ROOMS 50
#define MAX_SLOTS 50
#define NAME_LEN 80
#define ID_COURSES 1001
#define ID_PLAN 1002
#define ID_LOAD 1101
#define ID_VIEW 1102
#define ID_GENERATE 1103
#define ID_VALIDATE 1104
#define ID_EXPORT 1105
#define ID_ABOUT 1106
#define ID_EXIT 1107
#define ID_CARD_COURSES 1201
#define ID_CARD_FACULTY 1202
#define ID_CARD_ROOMS 1203
#define ID_CARD_SCHEDULED 1204
#define ID_CARD_REJECTED 1205
#define ID_STATUS 1301
#define ID_DAY_FILTER 1302
#define ID_VIEW_TIMETABLE 1303

#define COL_BG RGB(243,247,252)
#define COL_NAV RGB(22,38,63)
#define COL_PRIMARY RGB(38,94,181)
#define COL_PRIMARY_DARK RGB(27,72,143)
#define COL_TEXT RGB(28,43,62)
#define COL_MUTED RGB(100,116,139)
#define COL_CARD RGB(255,255,255)
#define COL_LIGHTBTN RGB(230,237,247)
#define COL_GREEN RGB(35,139,91)
#define COL_RED RGB(190,60,60)

typedef struct { int id, faculty, group, students, duration; char name[NAME_LEN]; } Course;
typedef struct { int id, capacity; char name[NAME_LEN]; } Room;
typedef struct { int id, day, period; } Slot;
typedef struct { int courseIndex, roomIndex, slotIndex; } Assignment;

static Course courses[MAX_COURSES];
static Room rooms[MAX_ROOMS];
static Slot slots[MAX_SLOTS];
static Assignment plan[MAX_COURSES];
static int courseCount=0, roomCount=0, slotCount=0, planCount=0;
static HWND hMain,hCourses,hPlan,hStatus,hDayFilter;
static HWND hCardCourses,hCardFaculty,hCardRooms,hCardScheduled,hCardRejected;
static HFONT fTitle,fHeading,fNormal,fSmall,fButton,fCard;
static HBRUSH bBg,bNav,bCard;
static const char *days[]={"Monday","Tuesday","Wednesday","Thursday","Friday"};
static const char *periods[]={"09:00-10:00","10:00-11:00","11:00-12:00","12:00-13:00","14:00-15:00","15:00-16:00"};

static void setFont(HWND h,HFONT f){ SendMessageA(h,WM_SETFONT,(WPARAM)f,TRUE); }
static HWND label(HWND p,const char *t,int x,int y,int w,int h,int id,HFONT f){ HWND c=CreateWindowA("STATIC",t,WS_CHILD|WS_VISIBLE,x,y,w,h,p,(HMENU)(INT_PTR)id,NULL,NULL); setFont(c,f); return c; }
static HWND button(HWND p,const char *t,int id,int x,int y,int w,int h){ HWND c=CreateWindowA("BUTTON",t,WS_CHILD|WS_VISIBLE|BS_OWNERDRAW,x,y,w,h,p,(HMENU)(INT_PTR)id,NULL,NULL); setFont(c,fButton); return c; }
static void addCol(HWND list,int i,int width,const char *text){ LVCOLUMNA c; ZeroMemory(&c,sizeof(c)); c.mask=LVCF_TEXT|LVCF_WIDTH|LVCF_SUBITEM; c.pszText=(LPSTR)text; c.cx=width; c.iSubItem=i; ListView_InsertColumn(list,i,&c); }
static void setCell(HWND list,int row,int col,const char *text){ if(col==0){ LVITEMA it; ZeroMemory(&it,sizeof(it)); it.mask=LVIF_TEXT; it.iItem=row; it.pszText=(LPSTR)text; ListView_InsertItem(list,&it); } else ListView_SetItemText(list,row,col,(LPSTR)text); }

static void addCourse(int id,const char *name,int faculty,int group,int students,int duration){ if(courseCount>=MAX_COURSES)return; courses[courseCount].id=id; courses[courseCount].faculty=faculty; courses[courseCount].group=group; courses[courseCount].students=students; courses[courseCount].duration=duration; strncpy(courses[courseCount].name,name,NAME_LEN-1); courses[courseCount].name[NAME_LEN-1]='\0'; courseCount++; }
static void addRoom(int id,const char *name,int cap){ if(roomCount>=MAX_ROOMS)return; rooms[roomCount].id=id; rooms[roomCount].capacity=cap; strncpy(rooms[roomCount].name,name,NAME_LEN-1); rooms[roomCount].name[NAME_LEN-1]='\0'; roomCount++; }
static void makeSlots(void){ int d,p; slotCount=0; for(d=0;d<5;d++)for(p=0;p<6;p++){ slots[slotCount].id=slotCount+1; slots[slotCount].day=d; slots[slotCount].period=p; slotCount++; } }

static void loadDemo(void){
    courseCount=roomCount=planCount=0;
    addCourse(101,"C Programming",1,1,58,1); addCourse(102,"Engineering Mathematics I",2,1,60,1); addCourse(103,"Engineering Physics",3,1,55,1); addCourse(104,"Data Structures",4,2,54,1); addCourse(105,"Digital Logic Design",5,2,48,1);
    addCourse(106,"Object Oriented Concepts",6,2,52,1); addCourse(107,"Computer Organization",7,3,50,1); addCourse(108,"Discrete Mathematics",2,3,56,1); addCourse(109,"Database Management Systems",8,3,58,1); addCourse(110,"Operating Systems",9,4,55,1);
    addCourse(111,"Computer Networks",10,4,52,1); addCourse(112,"Design and Analysis of Algorithms",4,4,50,1); addCourse(113,"Software Engineering",11,5,48,1); addCourse(114,"Web Technologies",12,5,45,1); addCourse(115,"Theory of Computation",13,5,47,1);
    addCourse(116,"Compiler Design",13,6,42,1); addCourse(117,"Artificial Intelligence",14,6,50,1); addCourse(118,"Machine Learning",14,6,46,1); addCourse(119,"Cloud Computing",15,7,44,1); addCourse(120,"Cyber Security",16,7,48,1);
    addCourse(121,"Data Mining",17,7,43,1); addCourse(122,"Big Data Analytics",17,8,40,1); addCourse(123,"Internet of Things",18,8,45,1); addCourse(124,"Mobile Application Development",12,8,42,1); addCourse(125,"Computer Graphics",19,9,38,1);
    addCourse(126,"Probability and Statistics",20,9,55,1); addCourse(127,"Linear Algebra",2,9,50,1); addCourse(128,"Communication Skills",21,10,60,1); addCourse(129,"Environmental Studies",22,10,60,1); addCourse(130,"Professional Ethics",23,10,58,1);
    addCourse(131,"Microprocessors",7,11,46,1); addCourse(132,"Embedded Systems",18,11,40,1); addCourse(133,"Advanced Java Concepts",6,11,48,1); addCourse(134,"Information Security",16,12,44,1); addCourse(135,"Distributed Systems",15,12,42,1);
    addCourse(136,"Natural Language Processing",14,12,38,1); addCourse(137,"Deep Learning",14,13,36,1); addCourse(138,"Blockchain Technology",24,13,40,1); addCourse(139,"Human Computer Interaction",11,13,45,1); addCourse(140,"Project Management",23,14,50,1);
    addCourse(141,"C Programming Lab",1,1,30,1); addCourse(142,"Data Structures Lab",4,2,30,1); addCourse(143,"DBMS Lab",8,3,30,1); addCourse(144,"Networks Lab",10,4,28,1); addCourse(145,"Operating Systems Lab",9,4,28,1);
    addCourse(146,"AI and ML Lab",14,6,26,1); addCourse(147,"Web Technology Lab",12,5,30,1); addCourse(148,"IoT Lab",18,8,24,1); addCourse(149,"Software Engineering Lab",11,5,30,1); addCourse(150,"Major Project",25,14,32,1);

    addRoom(1,"Lecture Hall A",120); addRoom(2,"Lecture Hall B",100); addRoom(3,"Room 101",70); addRoom(4,"Room 102",65); addRoom(5,"Room 103",60); addRoom(6,"Room 201",60); addRoom(7,"Room 202",55); addRoom(8,"Room 203",50); addRoom(9,"Seminar Hall",80); addRoom(10,"Tutorial Room 1",45); addRoom(11,"Tutorial Room 2",45); addRoom(12,"Computer Lab 1",35); addRoom(13,"Computer Lab 2",35); addRoom(14,"Networks Lab",30); addRoom(15,"IoT Lab",30);
    makeSlots();
}

static void mergeCourses(Course a[],Course tmp[],int l,int m,int r){ int i=l,j=m+1,k=l; while(i<=m&&j<=r)tmp[k++]=(a[i].students>=a[j].students)?a[i++]:a[j++]; while(i<=m)tmp[k++]=a[i++]; while(j<=r)tmp[k++]=a[j++]; for(i=l;i<=r;i++)a[i]=tmp[i]; }
static void mergeSortRec(Course a[],Course tmp[],int l,int r){ int m; if(l>=r)return; m=l+(r-l)/2; mergeSortRec(a,tmp,l,m); mergeSortRec(a,tmp,m+1,r); mergeCourses(a,tmp,l,m,r); }
static void sortByEnrollment(void){ Course tmp[MAX_COURSES]; if(courseCount>1)mergeSortRec(courses,tmp,0,courseCount-1); }
static int conflict(int ci,int ri,int si){ int k; Course *c=&courses[ci]; Slot *s=&slots[si]; for(k=0;k<planCount;k++){ Course *old=&courses[plan[k].courseIndex]; Slot *os=&slots[plan[k].slotIndex]; if(os->day==s->day&&os->period==s->period){ if(old->faculty==c->faculty||old->group==c->group||plan[k].roomIndex==ri)return 1; } } return 0; }
static int generateGreedy(void){ int ci,si,ri,placed; planCount=0; sortByEnrollment(); for(ci=0;ci<courseCount;ci++){ placed=0; for(si=0;si<slotCount&&!placed;si++){ for(ri=0;ri<roomCount;ri++){ if(rooms[ri].capacity<courses[ci].students)continue; if(!conflict(ci,ri,si)){ plan[planCount].courseIndex=ci; plan[planCount].roomIndex=ri; plan[planCount].slotIndex=si; planCount++; placed=1; break; } } } } return planCount; }
static int validatePlan(void){ int i,j; for(i=0;i<planCount;i++){ Course *a=&courses[plan[i].courseIndex]; Room *r=&rooms[plan[i].roomIndex]; Slot *s=&slots[plan[i].slotIndex]; if(r->capacity<a->students)return 0; for(j=i+1;j<planCount;j++){ Course *b=&courses[plan[j].courseIndex]; Slot *t=&slots[plan[j].slotIndex]; if(s->day==t->day&&s->period==t->period&&(a->faculty==b->faculty||a->group==b->group||plan[i].roomIndex==plan[j].roomIndex))return 0; } } return 1; }
static int facultyCount(void){ int seen[100]={0},n=0,i; for(i=0;i<courseCount;i++)if(courses[i].faculty>=0&&courses[i].faculty<100&&!seen[courses[i].faculty]){seen[courses[i].faculty]=1;n++;} return n; }
static void updateCards(void){ char b[64]; sprintf(b,"%d\r\nCourses",courseCount);SetWindowTextA(hCardCourses,b); sprintf(b,"%d\r\nFaculty",facultyCount());SetWindowTextA(hCardFaculty,b); sprintf(b,"%d\r\nRooms",roomCount);SetWindowTextA(hCardRooms,b); sprintf(b,"%d\r\nScheduled",planCount);SetWindowTextA(hCardScheduled,b); sprintf(b,"%d\r\nRejected",courseCount-planCount);SetWindowTextA(hCardRejected,b); }
static void showCourses(void){ int i; char b[128]; ListView_DeleteAllItems(hCourses); for(i=0;i<courseCount;i++){ sprintf(b,"%d",courses[i].id);setCell(hCourses,i,0,b); setCell(hCourses,i,1,courses[i].name); sprintf(b,"F-%02d",courses[i].faculty);setCell(hCourses,i,2,b); sprintf(b,"G-%02d",courses[i].group);setCell(hCourses,i,3,b); sprintf(b,"%d",courses[i].students);setCell(hCourses,i,4,b); sprintf(b,"%d hr",courses[i].duration);setCell(hCourses,i,5,b); } sprintf(b,"Course catalog refreshed: %d courses across %d faculty members and %d rooms.",courseCount,facultyCount(),roomCount);SetWindowTextA(hStatus,b); updateCards(); }
static int selectedDay(void){
    int choice=(int)SendMessageA(hDayFilter,CB_GETCURSEL,0,0);
    return choice-1; /* -1 means Whole Week, 0 means Monday, etc. */
}

static void showTimetable(void){
    int i,row=0;
    int dayFilter=selectedDay();
    char b[128];

    ListView_DeleteAllItems(hPlan);

    for(i=0;i<planCount;i++){
        Course *c=&courses[plan[i].courseIndex];
        Room *r=&rooms[plan[i].roomIndex];
        Slot *s=&slots[plan[i].slotIndex];

        /* If a particular day is selected, skip other days. */
        if(dayFilter>=0 && s->day!=dayFilter) continue;

        sprintf(b,"%d",c->id); setCell(hPlan,row,0,b);
        setCell(hPlan,row,1,c->name);
        setCell(hPlan,row,2,days[s->day]);
        setCell(hPlan,row,3,periods[s->period]);
        setCell(hPlan,row,4,r->name);
        sprintf(b,"F-%02d",c->faculty); setCell(hPlan,row,5,b);
        sprintf(b,"G-%02d",c->group); setCell(hPlan,row,6,b);
        row++;
    }

    if(dayFilter==-1)
        sprintf(b,"Showing whole week: %d scheduled, %d rejected.",planCount,courseCount-planCount);
    else
        sprintf(b,"Showing %s timetable: %d classes on this day.",days[dayFilter],row);

    SetWindowTextA(hStatus,b);
    updateCards();
}

static void exportCSV(void){ OPENFILENAMEA ofn; char path[MAX_PATH]="timetable.csv"; FILE *f; int i; ZeroMemory(&ofn,sizeof(ofn));ofn.lStructSize=sizeof(ofn);ofn.hwndOwner=hMain;ofn.lpstrFilter="CSV Files (*.csv)\0*.csv\0All Files (*.*)\0*.*\0";ofn.lpstrFile=path;ofn.nMaxFile=MAX_PATH;ofn.Flags=OFN_OVERWRITEPROMPT;ofn.lpstrDefExt="csv";if(!GetSaveFileNameA(&ofn))return;f=fopen(path,"w");if(!f){MessageBoxA(hMain,"Could not create the CSV file.","Export error",MB_ICONERROR);return;}fprintf(f,"course_id,course_name,faculty_id,student_group,students,room,day,time\n");for(i=0;i<planCount;i++){Course *c=&courses[plan[i].courseIndex];Room *r=&rooms[plan[i].roomIndex];Slot *s=&slots[plan[i].slotIndex];fprintf(f,"%d,\"%s\",%d,%d,%d,\"%s\",%s,%s\n",c->id,c->name,c->faculty,c->group,c->students,r->name,days[s->day],periods[s->period]);}fclose(f);SetWindowTextA(hStatus,"Timetable exported successfully to CSV.");MessageBoxA(hMain,"Timetable exported successfully.","Export Complete",MB_ICONINFORMATION); }
static void showValidation(void){ char b[400]; if(planCount==0){MessageBoxA(hMain,"Generate a timetable first, then run validation.","Validation",MB_ICONWARNING);return;} sprintf(b,"VALIDATION RESULT: %s\n\nScheduled: %d/%d\nRejected: %d\n\nHard constraints checked:\n- Classroom capacity\n- Same-room overlap\n- Faculty overlap\n- Student-group overlap",validatePlan()?"PASS":"FAIL",planCount,courseCount,courseCount-planCount);MessageBoxA(hMain,b,"Timetable Validation",validatePlan()?MB_ICONINFORMATION:MB_ICONERROR); }
static void drawButton(const DRAWITEMSTRUCT *d){ RECT r=d->rcItem; int primary=(d->CtlID==ID_GENERATE); COLORREF bg=primary?COL_PRIMARY:COL_LIGHTBTN; HBRUSH br; char t[80]; if(d->itemState&ODS_SELECTED)bg=primary?COL_PRIMARY_DARK:RGB(210,220,235);br=CreateSolidBrush(bg);FillRect(d->hDC,&r,br);DeleteObject(br);SetBkMode(d->hDC,TRANSPARENT);SetTextColor(d->hDC,primary?RGB(255,255,255):COL_TEXT);GetWindowTextA(d->hwndItem,t,80);DrawTextA(d->hDC,t,-1,&r,DT_CENTER|DT_VCENTER|DT_SINGLELINE); }

static LRESULT CALLBACK WndProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
    switch(msg){
    case WM_CREATE:{
        HWND c; hMain=hwnd; InitCommonControls();
        fTitle=CreateFontA(-27,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,DEFAULT_QUALITY,0,"Segoe UI"); fHeading=CreateFontA(-18,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,DEFAULT_QUALITY,0,"Segoe UI"); fNormal=CreateFontA(-15,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,DEFAULT_QUALITY,0,"Segoe UI"); fSmall=CreateFontA(-13,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,DEFAULT_QUALITY,0,"Segoe UI"); fButton=CreateFontA(-14,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,DEFAULT_QUALITY,0,"Segoe UI"); fCard=CreateFontA(-19,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,DEFAULT_QUALITY,0,"Segoe UI"); bBg=CreateSolidBrush(COL_BG);bNav=CreateSolidBrush(COL_NAV);bCard=CreateSolidBrush(COL_CARD);
        c=label(hwnd,"UTME",25,28,190,38,0,fTitle);SetWindowLongPtr(c,GWL_STYLE,GetWindowLongPtr(c,GWL_STYLE)|SS_CENTER);c=label(hwnd,"Timetable Management",25,68,190,22,0,fSmall);SetWindowLongPtr(c,GWL_STYLE,GetWindowLongPtr(c,GWL_STYLE)|SS_CENTER);label(hwnd,"DASHBOARD",28,125,170,22,0,fSmall);label(hwnd,"Course Catalog",45,170,165,26,0,fHeading);label(hwnd,"Timetable",45,214,165,26,0,fHeading);label(hwnd,"Conflict Validation",45,258,170,26,0,fHeading);label(hwnd,"CSV Export",45,302,165,26,0,fHeading);label(hwnd,"C11 + Win32 API",34,742,170,22,0,fSmall);
        label(hwnd,"University Timetable & Classroom Allocation Engine",255,24,760,38,0,fTitle);label(hwnd,"Greedy scheduling  |  Merge Sort  |  Room, faculty and student-group conflict detection",255,64,850,24,0,fNormal);
        hCardCourses=label(hwnd,"",255,105,160,68,ID_CARD_COURSES,fCard);hCardFaculty=label(hwnd,"",428,105,160,68,ID_CARD_FACULTY,fCard);hCardRooms=label(hwnd,"",601,105,160,68,ID_CARD_ROOMS,fCard);hCardScheduled=label(hwnd,"",774,105,160,68,ID_CARD_SCHEDULED,fCard);hCardRejected=label(hwnd,"",947,105,160,68,ID_CARD_REJECTED,fCard);
        label(hwnd,"Course Catalog",255,196,230,28,0,fHeading);button(hwnd,"Reload Demo Data",ID_LOAD,658,190,135,34);button(hwnd,"View / Refresh Courses",ID_VIEW,803,190,155,34);button(hwnd,"Generate Timetable",ID_GENERATE,968,190,150,34);
        hCourses=CreateWindowA(WC_LISTVIEWA,"",WS_CHILD|WS_VISIBLE|LVS_REPORT|LVS_SINGLESEL,255,232,863,228,hwnd,(HMENU)ID_COURSES,NULL,NULL);setFont(hCourses,fNormal);addCol(hCourses,0,72,"ID");addCol(hCourses,1,285,"Course / Subject");addCol(hCourses,2,90,"Faculty");addCol(hCourses,3,90,"Group");addCol(hCourses,4,95,"Students");addCol(hCourses,5,90,"Duration");
        label(hwnd,"Generated Timetable",255,480,220,28,0,fHeading);
        label(hwnd,"View:",480,480,40,24,0,fNormal);
        hDayFilter=CreateWindowA("COMBOBOX","",WS_CHILD|WS_VISIBLE|CBS_DROPDOWNLIST,520,474,135,180,hwnd,(HMENU)ID_DAY_FILTER,NULL,NULL);
        setFont(hDayFilter,fNormal);
        SendMessageA(hDayFilter,CB_ADDSTRING,0,(LPARAM)"Whole Week");
        SendMessageA(hDayFilter,CB_ADDSTRING,0,(LPARAM)"Monday");
        SendMessageA(hDayFilter,CB_ADDSTRING,0,(LPARAM)"Tuesday");
        SendMessageA(hDayFilter,CB_ADDSTRING,0,(LPARAM)"Wednesday");
        SendMessageA(hDayFilter,CB_ADDSTRING,0,(LPARAM)"Thursday");
        SendMessageA(hDayFilter,CB_ADDSTRING,0,(LPARAM)"Friday");
        SendMessageA(hDayFilter,CB_SETCURSEL,0,0);
        button(hwnd,"Open Timetable",ID_VIEW_TIMETABLE,665,474,120,34);
        button(hwnd,"Validate",ID_VALIDATE,795,474,85,34);
        button(hwnd,"Export CSV",ID_EXPORT,890,474,100,34);
        button(hwnd,"About",ID_ABOUT,1000,474,65,34);
        button(hwnd,"Exit",ID_EXIT,1075,474,43,34);
        hPlan=CreateWindowA(WC_LISTVIEWA,"",WS_CHILD|WS_VISIBLE|LVS_REPORT|LVS_SINGLESEL,255,516,863,196,hwnd,(HMENU)ID_PLAN,NULL,NULL);setFont(hPlan,fNormal);addCol(hPlan,0,60,"ID");addCol(hPlan,1,240,"Course");addCol(hPlan,2,90,"Day");addCol(hPlan,3,110,"Time");addCol(hPlan,4,140,"Room");addCol(hPlan,5,85,"Faculty");addCol(hPlan,6,85,"Group");
        hStatus=label(hwnd,"Ready.",255,727,863,28,ID_STATUS,fNormal);loadDemo();showCourses();return 0; }
    case WM_COMMAND:switch(LOWORD(wp)){case ID_LOAD:loadDemo();ListView_DeleteAllItems(hPlan);showCourses();SetWindowTextA(hStatus,"Demo dataset reloaded: 50 courses, 25 faculty IDs, 14 student groups, 15 rooms and 30 weekly time slots.");break;case ID_VIEW:showCourses();MessageBoxA(hwnd,"Course catalog refreshed successfully.","View Courses",MB_ICONINFORMATION);break;case ID_GENERATE:generateGreedy();SendMessageA(hDayFilter,CB_SETCURSEL,0,0);showTimetable();break;case ID_VIEW_TIMETABLE:if(planCount)showTimetable();else MessageBoxA(hwnd,"Generate a timetable first.","Timetable",MB_ICONWARNING);break;case ID_DAY_FILTER:if(HIWORD(wp)==CBN_SELCHANGE && planCount)showTimetable();break;case ID_VALIDATE:showValidation();break;case ID_EXPORT:if(planCount)exportCSV();else MessageBoxA(hwnd,"Generate a timetable first.","Export",MB_ICONWARNING);break;case ID_ABOUT:MessageBoxA(hwnd,"University Timetable & Classroom Allocation Engine\n\nLanguage: C11\nGUI: Windows Win32 API\nAlgorithms: Greedy scheduling and Merge Sort\nValidation: room capacity, room conflicts, faculty conflicts and student-group conflicts\nDataset: 50 synthetic courses for project demonstration.","About UTME",MB_ICONINFORMATION);break;case ID_EXIT:DestroyWindow(hwnd);break;}return 0;
    case WM_DRAWITEM:drawButton((DRAWITEMSTRUCT*)lp);return TRUE;
    case WM_CTLCOLORSTATIC:{HDC dc=(HDC)wp;HWND c=(HWND)lp;int id=GetDlgCtrlID(c);RECT r;POINT p;SetBkMode(dc,TRANSPARENT);if(id>=ID_CARD_COURSES&&id<=ID_CARD_REJECTED){SetTextColor(dc,COL_TEXT);SetBkColor(dc,COL_CARD);return(LRESULT)bCard;}GetWindowRect(c,&r);p.x=r.left;p.y=r.top;ScreenToClient(hwnd,&p);if(p.x<230){SetTextColor(dc,RGB(235,241,250));SetBkColor(dc,COL_NAV);return(LRESULT)bNav;}SetTextColor(dc,id==ID_STATUS?COL_MUTED:COL_TEXT);SetBkColor(dc,COL_BG);return(LRESULT)bBg;}
    case WM_ERASEBKGND:{HDC dc=(HDC)wp;RECT r,side,cards[5]={{255,105,415,173},{428,105,588,173},{601,105,761,173},{774,105,934,173},{947,105,1107,173}};int i;GetClientRect(hwnd,&r);FillRect(dc,&r,bBg);side.left=0;side.top=0;side.right=230;side.bottom=r.bottom;FillRect(dc,&side,bNav);for(i=0;i<5;i++)FillRect(dc,&cards[i],bCard);return 1;}
    case WM_DESTROY:DeleteObject(fTitle);DeleteObject(fHeading);DeleteObject(fNormal);DeleteObject(fSmall);DeleteObject(fButton);DeleteObject(fCard);DeleteObject(bBg);DeleteObject(bNav);DeleteObject(bCard);PostQuitMessage(0);return 0; }
    return DefWindowProcA(hwnd,msg,wp,lp);
}

int WINAPI WinMain(HINSTANCE inst,HINSTANCE prev,LPSTR cmd,int show){ const char CLASS_NAME[]="TimetableEngineWindow";WNDCLASSA wc;MSG msg;(void)prev;(void)cmd;ZeroMemory(&wc,sizeof(wc));wc.lpfnWndProc=WndProc;wc.hInstance=inst;wc.lpszClassName=CLASS_NAME;wc.hCursor=LoadCursor(NULL,IDC_ARROW);wc.hIcon=LoadIcon(NULL,IDI_APPLICATION);wc.hbrBackground=NULL;if(!RegisterClassA(&wc))return 1;hMain=CreateWindowA(CLASS_NAME,"University Timetable Engine - C Project",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,45,25,1160,815,NULL,NULL,inst,NULL);if(!hMain)return 1;ShowWindow(hMain,show);UpdateWindow(hMain);while(GetMessageA(&msg,NULL,0,0)>0){TranslateMessage(&msg);DispatchMessageA(&msg);}return(int)msg.wParam;}
