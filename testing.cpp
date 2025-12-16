#include<iostream>
#include<string>
#include<fstream>
class worker
{
    public:
    virtual ~worker(){}
    int id;
    std::string name;
    worker(int o_id,std::string o_name)
    {
        id=o_id;
        name=o_name;
    }
    virtual void showinfo()=0;
};
class employee:public worker 
{
    public:
    employee(int o_id,std::string o_name):worker(o_id,o_name){}
    virtual void showinfo()
    {
        std::cout<<"职工 编号："<<id<<"  姓名："<<name<<std::endl;
    }
};
class manager:public worker 
{
    public:
    manager(int o_id,std::string o_name):worker(o_id,o_name){}
    virtual void showinfo()
    {
        std::cout<<"经理 编号："<<id<<"  姓名："<<name<<std::endl;
    }
};
class boss:public worker 
{
    public:
    boss(int o_id,std::string o_name):worker(o_id,o_name){}
    virtual void showinfo()
    {
        std::cout<<"老板 编号："<<id<<"  姓名："<<name<<std::endl;
    }
};
class workersystem
{
    private:
    worker** arrptr;
    int w_num;
    int capacity;
    public:
    workersystem():w_num(0),capacity(5)
    {
        arrptr=new worker*[capacity];
        for(int i=0;i<capacity;i++)
        {
            arrptr[i]=nullptr;
        }
    }
    ~workersystem()
    {
        for(int i=0;i<w_num;i++)
        {
            if(arrptr[i]!=nullptr)
            {
                delete arrptr[i];
                arrptr[i]=nullptr;
            }
        }
        if(arrptr!=nullptr)
        {
            delete arrptr;
            arrptr=nullptr;
        }
    }
    void capacityrevise(int newcapacity)
    {
        if(newcapacity<w_num)
        {
            std::cout<<"扩容失败，请检查数据是否合法"<<std::endl;
        }
        worker** newarr=new worker*[newcapacity];
        for(int i=0;i<w_num;i++)
        {
           newarr[i]=arrptr[i]; 
        }
        for(int i=w_num;i<newcapacity;i++)
        {
            newarr[i]=nullptr;
        }
        delete[] arrptr;
        arrptr=newarr;
        capacity=newcapacity;
    }
    void workeradd()
    {
        if(capacity<=w_num)
        {
            capacityrevise(capacity*2);
        }
        int id;
        std::string name;
        int choice;
        worker* wptr;
        std::cout<<"请输入职工编号："<<std::endl;
        std::cin>>id;
        for(int i=0;i<w_num;i++)
        {
            if(arrptr[i]->id==id)
            {
                std::cout<<"编号已存在！"<<std::endl;
                return;
            }
        }
        std::cout<<"请输入职工姓名："<<std::endl;
        std::cin>>name;
        std::cout<<"该员工为：1.职工2.经理3.老板"<<std::endl;
        while(1)
        {
            std::cin>>choice;
            switch(choice)
            {
                case 1:
                wptr=new employee(id,name);
                break;
                case 2:
                wptr=new manager(id,name);
                break;
                case 3:
                wptr=new boss(id,name);
                break;
                default:
                std::cout<<"错误输入，请重试"<<std::endl;
                continue;
            }
            arrptr[w_num]=wptr;
            w_num++;
            std::cout<<"员工添加成功"<<std::endl;
            break;
        }
    }
    void workershow()
    {
        if(w_num<=0)
        {
            std::cout<<"文件为空，员工不存在"<<std::endl;
        }
        else
        {
            for(int i=0;i<w_num;i++)
            {
                arrptr[i]->showinfo();
            }
        }
    }
    int workerindex(int id)
    {
        int index=-1;
        for(int i=0;i<w_num;i++)
        {
            if(id==arrptr[i]->id)
            {
                index=i;
            }
        }
        return index;
    }
    void workerdelete()
    {
        int id;
        int index;
        std::cout<<"请输入需要删除信息的员工编号,输入0退出"<<std::endl;
        do
        {
            if(!(std::cin>>id))
            {
                std::cin.clear();
                std::cin.ignore(1000,'\n');
                std::cout<<"非法输入！"<<std::endl;
                continue;
            }
            if(id==0)
            {
                std::cout<<"删除取消"<<std::endl;
                return;
            }
            index=workerindex(id);
            if(index==-1)
            {
                std::cout<<"未找到编号为"<<id<<"的员工"<<std::endl;
            }
        }while(index==-1);
        if(index==w_num-1)
        {
            delete arrptr[index];
            arrptr[index]=nullptr;
        }
        else
        {
            delete arrptr[index];
            arrptr[index]=arrptr[w_num-1];
            arrptr[w_num-1]=nullptr;
        }
        w_num--;
        std::cout<<"职工删除成功"<<std::endl;
    }
    void workerrevise()
    {
        int id;
        int index;
        std::cout<<"请输入需要修改信息的员工编号,输入0退出"<<std::endl;
        do
        {
            if(!(std::cin>>id))
            {
                std::cin.clear();
                std::cin.ignore(1000,'\n');
                std::cout<<"非法输入！"<<std::endl;
                continue;
            }
            if(id==0)
            {
                std::cout<<"修改取消"<<std::endl;
                return;
            }
            index=workerindex(id);
            if(index==-1)
            {
                std::cout<<"未找到编号为"<<id<<"的员工"<<std::endl;
            }
        }while(index==-1);
        int newid;
        std::string newname;
        int select;
        arrptr[index]->showinfo();
        std::cout<<"输入新编号"<<std::endl;
        std::cin>>newid;
        std::cout<<"输入新姓名"<<std::endl;
        std::cin>>newname;
        std::cout<<"该员工为：1.职工2.经理3.老板"<<std::endl;
        worker* wptr=nullptr;
        while(1)
        {
            std::cin>>select;
            switch(select)
            {
                case 1:
                wptr=new employee(newid,newname);
                break;
                case 2:
                wptr=new manager(newid,newname);
                break;
                case 3:
                wptr=new boss(newid,newname);
                break;
                default:
                std::cout<<"输入错误请重试"<<std::endl;
                continue;
            }
            delete arrptr[index];
            arrptr[index]=wptr;
            std::cout<<"修改成功,新员工信息"<<std::endl;
            arrptr[index]->showinfo();
            break;
        }
    }
    void workerfind()
    {
        int choice;
        int id;
        int index=-1;
        std::string inname;
        std::cout<<"1.编号查找2.姓名查找0.退出查找"<<std::endl;
        while(1)
        {
            if(!(std::cin>>choice))
            {
                std::cin.clear();
                std::cin.ignore(1000,'\n');
                std::cout<<"输入无效！"<<std::endl;
                continue;
            }
            switch(choice)
            {
                case 0:
                return;
                case 1:
                std::cout<<"请输入需要查找信息的员工编号,输入0退出"<<std::endl;
                do
                {
                    if(!(std::cin>>id))
                    {
                        std::cin.clear();
                        std::cin.ignore(1000,'\n');
                        std::cout<<"非法输入！"<<std::endl;
                        continue;
                    }
                    if(id==0)
                    {
                        std::cout<<"查找取消"<<std::endl;
                        return;
                    }
                    index=workerindex(id);
                    if(index==-1)
                    {
                        std::cout<<"未找到编号为"<<id<<"的员工,请重新输入"<<std::endl;
                        continue;
                    }
                    arrptr[index]->showinfo();           
                }while(index==-1);
                break;
                case 2:
                std::cout<<"请输入查找员工姓名,输入-1退出"<<std::endl;
                while(1)
                {
                    std::cin>>inname;
                    if(inname=="-1")
                    {
                        std::cout<<"退出查找"<<std::endl;
                        return;
                    }
                    for(int i=0;i<w_num;i++)
                    {
                        if(arrptr[i]->name==inname)
                        {
                            arrptr[i]->showinfo();
                            return;
                        }
                    }
                    std::cout<<"未找到姓名为"<<inname<<"的员工，请重新输入姓名"<<std::endl;
                }
                default:
                std::cout<<"输入无效！"<<std::endl;
                continue;
            }
        }            
    }
    void workersort()
    {
        for(int i=0;i<w_num;i++)
        {
            int minindex=i;
            for(int j=i+1;j<w_num;j++)
            {
                if(arrptr[j]->id<arrptr[minindex]->id)
                minindex=j;
            }
            if(minindex!=i)
            {
                worker* temp=arrptr[i];
                arrptr[i]=arrptr[minindex];
                arrptr[minindex]=temp;
            }
        }
        std::cout<<" 信息库已按编号升序排列！输入1可查看信息排列"<<std::endl;
        int choice;
        std::cin>>choice;
        if(choice==1)
        {
            workershow();
        }
        return;
    }
    void savefile(const std::string& filename="employee.txt")
    {
        std::ofstream outfile(filename);
        if(!outfile.is_open())
        {
            std::cout<<"文件打开失败！"<<std::endl;
            return;
        }
        
        for(int i=0;i<w_num;i++)
        {
            outfile<<arrptr[i]->id<<" "<<arrptr[i]->name<<" ";
            
            if(dynamic_cast<employee*>(arrptr[i]))
                outfile<<"1"<<std::endl;
            else if(dynamic_cast<manager*>(arrptr[i]))
                outfile<<"2"<<std::endl;
            else if(dynamic_cast<boss*>(arrptr[i]))
                outfile<<"3"<<std::endl;
        }
        
        outfile.close();
        std::cout<<"数据已保存到 "<<filename<<std::endl;
    }
    void loadfile(const std::string& filename="employee.txt")
    {
        std::ifstream infile(filename);
        if(!infile.is_open())
        {
            std::cout<<"员工信息文件不存在，创建新的数据库"<<std::endl;
            return;
        }
        
        int id, position;
        std::string name;
        
        while(infile>>id>>name>>position)
        {
            if(capacity<=w_num)
                capacityrevise(capacity*2);
            
            switch(position)
            {
                case 1:
                    arrptr[w_num]=new employee(id,name);
                    break;
                case 2:
                    arrptr[w_num]=new manager(id,name);
                    break;
                case 3:
                    arrptr[w_num]=new boss(id,name);
                    break;
                default:
                    std::cout<<"文件数据错误，跳过一条记录"<<std::endl;
                    continue;
            }
            w_num++;
        }
        
        infile.close();
        std::cout<<"已加载"<<w_num<<"条员工信息"<<std::endl;
    }
    void workerclean()
    {
        for(int i=0;i<w_num;i++)
        {
            if(arrptr[i]!=nullptr)
            {
                delete arrptr[i];
                arrptr[i]=nullptr;
            }
        }
        w_num=0;
        std::cout<<"所有员工信息已清空"<<std::endl;
    }
};
void showmenu()
{
    std::cout<<"******职工管理系统1.0*****"<<"\n";
    std::cout<<"******0.退出管理系统******"<<"\n";
    std::cout<<"******1.添加职工信息******"<<"\n";
    std::cout<<"******2.显示职工信息******"<<"\n";
    std::cout<<"******3.删除职工信息******"<<"\n";
    std::cout<<"******4.修改职工信息******"<<"\n";
    std::cout<<"******5.查找职工信息******"<<"\n";
    std::cout<<"******6.按照编号排序******"<<"\n";
    std::cout<<"******7.清空职工信息******"<<"\n";
}
void menu(workersystem& wsystem)
{
    while(1)
    {
        showmenu();
        int order=0;
        std::cin>>order;
        switch(order)
        {
            case 0:
            std::cout<<"欢迎下次使用"<<std::endl;
            return;
            case 1:
            wsystem.workeradd();
            break;
            case 2:
            wsystem.workershow();
            break;
            case 3:
            wsystem.workerdelete();
            break;
            case 4:
            wsystem.workerrevise();
            break;
            case 5:
            wsystem.workerfind();
            break;
            case 6:
            wsystem.workersort();
            break;
            case 7:
            wsystem.workerclean();
            break;
            default:
            std::cout<<"输入错误，请重新输入"<<std::endl;
        }
        system("pause");
        system("cls");
    }
}
int main()
{
    workersystem wsystem;
    wsystem.loadfile();
    menu(wsystem);
    wsystem.savefile();
}