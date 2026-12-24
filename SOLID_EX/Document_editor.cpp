#include<iostream>
#include<string>
#include<vector>
#include<fstream>

using namespace std;
// Abstraction for Document Elements. Using this we can extend in future if we want to allow differnt elements for our document editor.
class DocumentElement { 
public:
    virtual string render() = 0;
};

// Concrete implementation of Text and Image elements. (In future we can add more elememts like video,audio etc.)

class TextElement : public DocumentElement {
private:
    string text;
public:
    TextElement(string text){
        this->text = text;
    }
    string render() override {
        return text;
    }
};

class ImageElement : public DocumentElement {
private:
    string imagePath;
public:
    ImageElement(string imagePath){
        this->imagePath = imagePath;
    }
    string render() override {
        return "[Image: " + imagePath + "]";
    }
};

class NewlineElement : public DocumentElement {
public:
    string render() override{
        return "\n";
    }
};
class TabSpaceElement : public DocumentElement {
public:
    string render() override{
        return "\t";
    }
};
// Document class which will hold all the elements of the document and provide functionality to add elements and render the document.
class Document {
private:
    vector<DocumentElement*>documentElements;
public:
    void addElement(DocumentElement* element){
        documentElements.push_back(element);
    }
    string render(){
        string result;
        for(auto element:documentElements){
            result += element->render();
        }
        return result;
    }

};

// Persistence class which will provide functionality to save to either file or database. (In future we can add more persistence options like cloud storage etc.)
class Persistence {
public:
    virtual void save(string data) = 0;
};

//FiilePersistence class which will provide functionality to save to file.
class FileStorage : public Persistence {
public:
    void save(string data) override {
        ofstream outfile("document.txt");
        if(outfile){
            outfile << data;
            outfile.close();
            cout<<"Document saved to document.txt."<<endl;
        }
        else {
            cout<<"Error: Unable to open file for writing."<<endl;
        }
    }
};

class DBstorage : public Persistence {
public:
    void save(string data) override {
        cout<<"Document saved to database."<<endl;
    }
};

class DocumentEditor {
private:
    Document* document;
    Persistence*storage;
    string renderedDocument;
public:
    DocumentEditor(Document* document,Persistence*storage){
        this->document = document;
        this->storage =storage;
    }
    void addText(string text){
        document->addElement(new TextElement(text));
    }
    void addImage(string imagePath){
        document->addElement(new ImageElement(imagePath));
    }
    void addNewline(){
        document->addElement(new NewlineElement());
    }
    void addTabSpace(){
        document->addElement(new TabSpaceElement());
    }
    string renderDocument(){
        if(renderedDocument.empty()){
            renderedDocument = document->render();
        }
        return renderedDocument;
    }
    void saveDocument(){
        storage->save(renderDocument());
    }
};

int main(){
    Document* document = new Document();
    Persistence* storage = new FileStorage();
    DocumentEditor* editor = new DocumentEditor(document,storage);
    editor->addText("Hello World!");
    editor->addNewline();
    editor->addText("This is a real world docuemnt editor example.");
    editor->addNewline();
    editor->addImage("image.png");
    editor->addNewline();
    editor->addTabSpace();
    editor->addText("Indented text after tab space.");
    cout<<editor->renderDocument()<<endl;
    editor->saveDocument();
    return 0;
}