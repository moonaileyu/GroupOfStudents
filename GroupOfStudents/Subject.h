#pragma once
class Subject
{
private:
	char* name;

public:
	Subject();
	Subject(const char* n);
	~Subject();

	char* GetName() const;
	void SetName(const char* NewName);
};