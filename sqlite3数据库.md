## 1.1 数据库的概念

1> 数据：能够被计算机识别、存储、处理的用于描述客观信息的符号就称为数据
2> 数据库：是在数据库管理系统管理和控制之下，存放在存储介质上的数据的集合称为数据库
对于程序而言，数据库本质上可以理解成外部文件操作
3> 记录：能够描述一条数据的完整信息称为一条记录，例如一个学生的完整信息
4> 字段：能够描述数据的不可分割的最小单位，例如学生信息中的性别、身份证号
5> 常用的数据库：

	1、Oracle数据库：用于大型的数据库管理
	2、mysql数据库：用于小型的关系数据库管理
	3、sqlserver：也是用于小型的关系数据库
	4、selite：主要用于嵌入式linux开发的轻量级的数据库
## 1.2 sqlite3数据库的基础

1> 官网：[https://sqlite.org/]

 2> 一般linux系统是支持sqlite3数据库的，但是不一定安装头文件库了，想要安装sqlite3的头文 件库 

```
sudo   yum  install  sqlite-devel
```

验证是否装了sqlite3数据的头文件：  ls   /usr/include/sqlite3.h
如果不显示没有该文件，则说明，头文件库已经安装好了

## 1.3 数据库的常规操作

 1> 相关指令：在终端上直接可以执行的
1、创建数据库指令：sqlite3   数据库名字   即可创建/打开一个数据库
2、操作数据库分为两种：点命令和sql语句，点命令是以 点（.）开头的，没有分号结尾的，sql语句是没有点开头，必须以分号结尾
3、 点命令

常用的点命令：

```sqlite
.table :能够展示当前数据库中有哪些数据表
.quit : 退出数据库操作的命令行
.schema :查看数据表的结构
.header  on:展示数据信息时加表头
.mode  column: 以列的形式左对齐
```

### 2> sql语句：

专门用于对数据库进行增删改查操作的语法结构称为sql语句，所有的sql语句以分号结束

1、创建数据表

```sqlite
1、 create  table  表名 (字段名1 类型1，字段名2 类型2， 。。。 ，字段名n 类型n);  //创建一个数据表
2、 CREATE TABLE IF NOT EXISTS 表名 (字段名1 类型1，字段名2 类型2， 。。。 ，字段名n 类型n);  //即使创建同名的表不会报错
```

2、删除数据表

```sqlite
DROP TABLE database_name.table_name;
```

3、插入记录：有两种操作

```sqlite
1、 INSERT INTO TABLE_NAME [(column1, column2, column3,...columnN)]  VALUES (value1, value2,value3,...valueN);      
//可以选择指定字段添加
2、 INSERT INTO TABLE_NAME VALUES (value1,value2,value3,...valueN);    //全部字段添加
```

4、查询记录：

```sqlite
SELECT column1, column2, columnN FROM table_name;   //通过指定字段查找记录
SELECT * FROM table_name;            //查询所有信息
```

5、修改记录

```sqlite
UPDATE table_name SET column1 = value1, column2 = value2...., columnN = valueN WHERE [condition];
```

 6、删除记录

```sqlite
DELETE FROM table_name  WHERE [condition];
```

## 1.4 sqlite3数据库编程

在程序中对数据库操作，无外乎三种：**打开数据库、执行sql语句、关闭数据库**，想要使用这些函数，**需要链接sqlite3库， -lsqlite3**

1> 打开数据库函数

```c++
int sqlite3_open(
 const char *filename,   /* Database filename (UTF-8) */
 sqlite3 **ppDb          /* OUT: SQLite db handle */
 );
 /**
功能：打开或者创建一个数据库并打开
参数1：要打开的数据库名称，是一个字符串
参数2：返回打开的数据库句柄，是数据库的指针。如果没有内存分配sqlite3对象，那么会返回NULL
返回值：成功创建或打开数据库返回SQLITE_OK(0),失败返回错误码（注意不是置位错误码）
*/
```

2> 处理错误信息的函数

```c++
int sqlite3_errcode(sqlite3 *db);    //返回数据库句柄操作中错误码的值
const char *sqlite3_errmsg(sqlite3*);   //返回数据库句柄操作中的错误信息
```

3> 关闭数据库

```c++
int sqlite3_close(sqlite3*);
 /**
功能：关闭数据库句柄指针操作的数据库
参数：数据库句柄指针
返回值：成功返回SQLITE_OK，失败返回错误码
*/
```

4> 执行sql语句的函数

```c++
可以联序处理多条sql语句
int sqlite3_exec(
 sqlite3*,                          /* 已经打开的数据库句柄指针 */        
const char *sql,                     /* 要被执行的sql语句 */       
 int (*callback)(void*,int,char**,char**),  /* 回调函数 */
 void *,                                    /* 回调函数的第一个参数 */
 char **errmsg                              /* 错误信息 */
);
 /**
功能：在指定的数据库中执行给定的sql语句
返回值：成功返回SQLITE_OK失败返回错误码
如果有错误，需要调用sqlite3_free()释放参数5的内存

有关该函数的第三个参数：是一个函数指针，需要传递一个功能函数
如果sql语句是执行数据库的增删改操作，那么第三个参数填NULL即可
如果sql语句是进行查找操作，那么必须传递一个功能参数，查找的结果集中的每个结果都会执行该函数
*/
```



## 案例：

学生管理系统

```c++
#include<myhead.h>

//插入数据
void do_add(sqlite3* pdb) {
    //学号
    int numb;
    //姓名
    char name[20];
    //成绩
    double score;

    cout << "请输入学号:" ;
    cin >> numb;
    getchar();
    cout << "请输入姓名：";
    cin >> name;
    getchar();
    cout << "请输入成绩:";
    cin >> score;
    getchar();
    char sql[128] = "";
    sprintf(sql, "insert into student values(%d,'%s',%.2lf);", numb, name, score);
    char* errmsg;
    //执行sql语句
    if(sqlite3_exec(pdb, sql, NULL, NULL, &errmsg) != SQLITE_OK) {
        cout << "errno:" << sqlite3_errcode(pdb) << "  " << "msg:" << sqlite3_errmsg(pdb) << endl;
        sqlite3_free(errmsg);
        return;
    }
    cout << "添加成功" << endl;
}

//回调函数
int callback(void* arg, int cols, char** msgText, char** headText) {
    int flag = *(int*)arg;
    if(flag == 0) {
        for(int i = 0;i < cols;i++) {
            cout << *(headText + i) << "\t";
        }
        cout << endl;
        *(int*)arg = 1;
    }
    for(int i = 0;i < cols;i++) {
        cout << *(msgText + i) << "\t";
    }
    cout << endl;
    return 0;
}

//查找数据
void do_select(sqlite3* pdb) {
    char sql[128] = "select * from student;";
    char* errmsg;
    int flag = 0;
    //执行sql语句
    if(sqlite3_exec(pdb, sql, callback, &flag, &errmsg) != SQLITE_OK) {
        cout << "errno:" << sqlite3_errcode(pdb) << "  " << "msg:" << sqlite3_errmsg(pdb) << endl;
        sqlite3_free(errmsg);
        return;
    }
}

//删除数据
void do_delete(sqlite3* pdb) {
    int numb;
    cout << "请输入要删除的学生信息的学号：";
    cin >> numb;
    getchar();
    char sql[128] = "";
    char* errmsg;
    sprintf(sql, "delete from student where numb=%d", numb);
    //执行sql语句
    if(sqlite3_exec(pdb, sql, NULL, NULL, &errmsg) != SQLITE_OK) {
        cout << "errno:" << sqlite3_errcode(pdb) << "     " << sqlite3_errmsg(pdb);
        sqlite3_free(errmsg);
        return;
    }
    cout << "删除成功" << endl;
}

//修改数据
void do_update(sqlite3* pdb) {
    int numb;
    double score;

    cout << "请输入要修改的学生的学号:";
    cin >> numb;
    getchar();
    cout << "请输入要修改的成绩:";
    cin >> score;
    getchar();

    char sql[128] = "";
    char* errmsg;
    sprintf(sql, "update student set score=%.2lf where numb=%d;", score, numb);
    //执行sql语句
    if(sqlite3_exec(pdb, sql, NULL, NULL, &errmsg) != SQLITE_OK) {
        cout << "errno:" << sqlite3_errcode(pdb) << "     " << "errmsg:" << sqlite3_errmsg(pdb) << endl;
        sqlite3_free(errmsg);
        return;
    }
    cout << "修改成功" << endl;
}

int main(int argc, const char* argv[]) {
    //打开数据库
    sqlite3* pdb = NULL;
    if(sqlite3_open("./student.db", &pdb) != SQLITE_OK) {
        cout << "errno:" << sqlite3_errcode(pdb) << "  " << "msg:" << sqlite3_errmsg(pdb) << endl;
        return -1;
    }

    //创建表
    const char* sql = "create table if not exists student(numb int,name text,score double);";
    char* errmsg = NULL;
    if(sqlite3_exec(pdb, sql, NULL, NULL, &errmsg) != SQLITE_OK) {
        cout << "errno:" << sqlite3_errcode(pdb) << "  " << "msg:" << sqlite3_errmsg(pdb) << endl;
        sqlite3_free(errmsg);
        return -1;
    }

    int menu = -1;
    while(1) {
        system("clear");
        printf("\t\t-------XXX 学生管理系统-----------\n");
        printf("\t\t-------1、添加学生信息---------\n");
        printf("\t\t-------2、删除学生信息---------\n");
        printf("\t\t-------3、修改学生信息---------\n");
        printf("\t\t-------4、查找学生信息---------\n");
        printf("\t\t-------0、退出---------\n");
        printf("请输入功能：");
        scanf("%d", &menu);
        getchar();

        switch(menu) {
        case 1:
            do_add(pdb);
            cout << "输入任意字符清屏" << endl;
            getchar();
            break;
        case 2:
            do_delete(pdb);
            cout << "输入任意字符清屏" << endl;
            getchar();
            break;
        case 3:
            do_update(pdb);
            cout << "输入任意字符清屏" << endl;
            getchar();
            break;
        case 4:
            do_select(pdb);
            cout << "输入任意字符清屏" << endl;
            getchar();
            break;
        case 0:
            //关闭数据库
            sqlite3_close(pdb);
            exit(EXIT_SUCCESS);
        default:
            cout << "您输入的功能有误，请重新输入" << endl;
        }
    }
    return 0;
}
```

