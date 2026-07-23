#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Subject{
    public:
    string subjectname;
    int credit;
    float gradepoint;

    //constructor
    Subject(string name, int cr , float gp)
    {
        subjectname=name;
        credit=cr;
        gradepoint=gp;
    }
};

class Student{
    public :
    string name;
    vector<Subject>subjects;
    //constructor

    Student(string studentName)
    {
        name=studentName;
    }
    void addSubject(string subjectName, int credit , float gradepoint) //to add subject everytime
    {
        Subject newSubject(subjectName, credit, gradepoint);
        subjects.push_back(newSubject);  //to push in a vector
    }
    float calculatecgpa()
    {
        int totalcredit=0;
        float weightgradepoint=0;
        for(const Subject & subject:subjects) //for complete total entries 
        {
            totalcredit+=subject.credit; //access subject class credit
             weightgradepoint+=subject.credit*subject.gradepoint ;
        }
        return (totalcredit>0)?(weightgradepoint/totalcredit):0; 
    }

    void displaycgpa()
    {
        cout<<"studentname"<<name<<endl;
        float cgpa=calculatecgpa();
        cout<<"CGPA"<<cgpa<<endl;
    }
    void addsubject(string subjectname, int credit, float gradepoint);
};
int main()
{
    string studentname;
    int numsub;

    cout<<"enter student's name";
    getline(cin, studentname);

    cout<<"enter the number of subjects";
    cin>>numsub;
    Student student(studentname);

    for(int i=0;i<numsub;i++)
    {
        string subjectname;
        int credit;
        float gradepoint;

        cout<<"enter the subject's name";

        cin.ignore();
        getline(cin, subjectname);

        cout<<"enter the credit";
        cin>>credit;

        cout<<"enter the gradepoint";
        cin>>gradepoint;
        student.addSubject(subjectname, credit, gradepoint);
    }
    student.displaycgpa();
    return 0;
}