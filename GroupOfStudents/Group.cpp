#include "Group.h"
#include <iostream>
using namespace std;

Group::Group()
{
	name = nullptr;
	students = nullptr;
	StudentCount = 0;
	subjects = nullptr;
	SubjectCount = 0;
}

Group::Group(const char* n)
{
	name = new char[strlen(n) + 1];
	strcpy_s(name, strlen(n) + 1, n);
	students = nullptr;
	StudentCount = 0;
	subjects = nullptr;
	SubjectCount = 0;
}

Group::~Group()
{
	delete[] name;
	delete[] students;
	delete[] subjects;
}

void Group::AddStudent(const Student& s)
{
	Student* temp = new Student[StudentCount + 1];

	for (int i = 0; i < StudentCount; i++)
	{
		temp[i].SetName(students[i].GetName());
		temp[i].SetGrades(students[i].GetGrades(), students[i].GetSubjectCount());
	}
	temp[StudentCount].SetName(s.GetName());
	temp[StudentCount].SetGrades(s.GetGrades(), s.GetSubjectCount());

	delete[] students;
	students = temp;
	StudentCount++;
}

void Group::AddSubject(const Subject& s)
{
	Subject* temp = new Subject[SubjectCount + 1];

	for (int i = 0; i < SubjectCount; i++)
	{
		temp[i].SetName(subjects[i].GetName());
	}
	temp[SubjectCount].SetName(s.GetName());

	delete[] subjects;
	subjects = temp;
	SubjectCount++;
}

void Group::PrintGradesTable()
{
	cout << "Group grading table: " << name << endl;
	cout << '\t';

	for (int j = 0; j < SubjectCount; j++)
	{
		cout << subjects[j].GetName() << '\t';
	}
	cout << endl;

	for (int i = 0; i < StudentCount; i++)
	{
		cout << students[i].GetName() << '\t';
		int* grades = students[i].GetGrades();

		for (int j = 0; j < students[i].GetSubjectCount(); j++)
		{
			cout << grades[j] << '\t';
		}
		cout << endl;
	}
}

double Group::AverageStudent(int index)
{
	int* grades = students[index].GetGrades();
	int count = students[index].GetSubjectCount();
	int sum = 0;

	for (int i = 0; i < count; i++)
	{
		sum += grades[i];
	}
	return (double)sum / count;
}

double Group::AverageSubject(int index)
{
	int sum = 0;

	for (int i = 0; i < StudentCount; i++)
	{
		sum += students[i].GetGrades()[index];
	}
	return (double)sum / StudentCount;
}

double Group::AverageGroup()
{
	double sum = 0;

	for (int i = 0; i < StudentCount; i++)
	{
		sum += AverageStudent(i);
	}
	return sum / StudentCount;
}

void Group::MinMaxSubject(int index)
{
	int min = students[0].GetGrades()[index];
	int max = students[0].GetGrades()[index];

	for (int i = 1; i < StudentCount; i++)
	{
		int grade = students[i].GetGrades()[index];
		if (grade < min) min = grade;
		if (grade > max) max = grade;
	}

	cout << "Subject: " << subjects[index].GetName() << " Min: " << min << " Max: " << max << endl;
}