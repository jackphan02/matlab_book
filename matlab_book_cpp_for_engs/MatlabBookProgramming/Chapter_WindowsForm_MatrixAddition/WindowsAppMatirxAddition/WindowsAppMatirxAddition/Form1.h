#pragma once

namespace WindowsAppMatirxAddition {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

  using namespace MathWorks::MATLAB::NET::Arrays ;
  using namespace MathWorks::MATLAB::NET::Utility ;

  using namespace PlusNameSpace ;

	/// <summary>
	/// Summary for Form1
	///
	/// WARNING: If you change the name of this class, you will need to change the
	///          'Resource File Name' property for the managed resource compiler tool
	///          associated with all .resx files this class depends on.  Otherwise,
	///          the designers will not be able to interact properly with localized
	///          resources associated with this form.
	/// </summary>
	public ref class Form1 : public System::Windows::Forms::Form
	{
	public:
		Form1(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
      InitMatrixes() ;
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~Form1()
		{
			if (components)
			{
				delete components;
			}
		}
  private: System::Windows::Forms::Label^  labelCalcInfo;
  private: System::Windows::Forms::Label^  labelEqualSign;
  private: System::Windows::Forms::Label^  labelPlusSign;
  private: System::Windows::Forms::Label^  Label3;
  private: System::Windows::Forms::Label^  Label2;
  private: System::Windows::Forms::Label^  Label1;
  private: System::Windows::Forms::Button^  ButtonMatrixAddition;
  protected: 

	private:
    
    array<TextBox^,2>^ TextBoxMatrixA ;
    array<TextBox^,2>^ TextBoxMatrixB ;
    array<TextBox^,2>^ TextBoxMatrixC ;

    System::Drawing::Point StartPoint ;    
    int TextboxLength ;
    int TextboxHeight ;

    static int NumRow = 3 ;
    static int NumCol = 2 ;

    array<double,2>^ MatrixA_data ;
    array<double,2>^ MatrixB_data ;
    array<double,2>^ MatrixC_data ;

		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
      this->labelCalcInfo = (gcnew System::Windows::Forms::Label());
      this->labelEqualSign = (gcnew System::Windows::Forms::Label());
      this->labelPlusSign = (gcnew System::Windows::Forms::Label());
      this->Label3 = (gcnew System::Windows::Forms::Label());
      this->Label2 = (gcnew System::Windows::Forms::Label());
      this->Label1 = (gcnew System::Windows::Forms::Label());
      this->ButtonMatrixAddition = (gcnew System::Windows::Forms::Button());
      this->SuspendLayout();
      // 
      // labelCalcInfo
      // 
      this->labelCalcInfo->AutoSize = true;
      this->labelCalcInfo->Location = System::Drawing::Point(173, 150);
      this->labelCalcInfo->Name = L"labelCalcInfo";
      this->labelCalcInfo->Size = System::Drawing::Size(16, 13);
      this->labelCalcInfo->TabIndex = 10;
      this->labelCalcInfo->Text = L"...";
      this->labelCalcInfo->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
      // 
      // labelEqualSign
      // 
      this->labelEqualSign->AutoSize = true;
      this->labelEqualSign->Location = System::Drawing::Point(252, 79);
      this->labelEqualSign->Name = L"labelEqualSign";
      this->labelEqualSign->Size = System::Drawing::Size(13, 13);
      this->labelEqualSign->TabIndex = 8;
      this->labelEqualSign->Text = L"=";
      // 
      // labelPlusSign
      // 
      this->labelPlusSign->AutoSize = true;
      this->labelPlusSign->Location = System::Drawing::Point(102, 79);
      this->labelPlusSign->Name = L"labelPlusSign";
      this->labelPlusSign->Size = System::Drawing::Size(13, 13);
      this->labelPlusSign->TabIndex = 9;
      this->labelPlusSign->Text = L"+";
      // 
      // Label3
      // 
      this->Label3->AutoSize = true;
      this->Label3->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, 
        System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, 
        static_cast<System::Byte>(0)));
      this->Label3->Location = System::Drawing::Point(283, 24);
      this->Label3->Name = L"Label3";
      this->Label3->Size = System::Drawing::Size(49, 13);
      this->Label3->TabIndex = 7;
      this->Label3->Text = L"MatrixC";
      // 
      // Label2
      // 
      this->Label2->AutoSize = true;
      this->Label2->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, 
        System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, 
        static_cast<System::Byte>(0)));
      this->Label2->Location = System::Drawing::Point(158, 24);
      this->Label2->Name = L"Label2";
      this->Label2->Size = System::Drawing::Size(49, 13);
      this->Label2->TabIndex = 5;
      this->Label2->Text = L"MatrixB";
      // 
      // Label1
      // 
      this->Label1->AutoSize = true;
      this->Label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, 
        System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, 
        static_cast<System::Byte>(0)));
      this->Label1->Location = System::Drawing::Point(30, 24);
      this->Label1->Name = L"Label1";
      this->Label1->Size = System::Drawing::Size(49, 13);
      this->Label1->TabIndex = 6;
      this->Label1->Text = L"MatrixA";
      // 
      // ButtonMatrixAddition
      // 
      this->ButtonMatrixAddition->Font = (gcnew System::Drawing::Font
        (L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Bold, 
        System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
      this->ButtonMatrixAddition->Location = System::Drawing::Point(146, 197);
      this->ButtonMatrixAddition->Name = L"ButtonMatrixAddition";
      this->ButtonMatrixAddition->Size = System::Drawing::Size(75, 23);
      this->ButtonMatrixAddition->TabIndex = 4;
      this->ButtonMatrixAddition->Text = L"Calculate";
      this->ButtonMatrixAddition->UseVisualStyleBackColor = true;
      this->ButtonMatrixAddition->Click += gcnew System::EventHandler(
                                         this, &Form1::ButtonMatrixAddition_Click);
      // 
      // Form1
      // 
      this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
      this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
      this->ClientSize = System::Drawing::Size(409, 261);
      this->Controls->Add(this->labelCalcInfo);
      this->Controls->Add(this->labelEqualSign);
      this->Controls->Add(this->labelPlusSign);
      this->Controls->Add(this->Label3);
      this->Controls->Add(this->Label2);
      this->Controls->Add(this->Label1);
      this->Controls->Add(this->ButtonMatrixAddition);
      this->Name = L"Form1";
      this->Text = L"Form1";
      this->ResumeLayout(false);
      this->PerformLayout();

    }
#pragma endregion
  private: System::Void ButtonMatrixAddition_Click
             (System::Object^  sender, System::EventArgs^  e) {

      ////////// get matrix A /////////////             
      try {
        GetMatrixA() ;
      }
      catch(...)
      {
        MessageBox::Show("Data in matrix A is not valid") ;
        return ;
      }
             
      ////////// get matrix B /////////////
      try {
        GetMatrixB() ;
      }
      catch(...) {
        MessageBox::Show("Data in matrix B is not valid") ;
        return ;
      }

      this->labelCalcInfo->Text = "Calculation is in process. Please wait.";
      this->Invalidate() ;
      this->Refresh() ;
        
      /////////////// calculate matrix C ////////////
      GetMatrixC() ;

    }

  /* *************************** */
  void InitMatrixes() 
  {
    TextBoxMatrixA = gcnew array<TextBox^,2> (NumRow, NumCol) ;
    TextBoxMatrixB = gcnew array<TextBox^,2> (NumRow, NumCol) ;
    TextBoxMatrixC = gcnew array<TextBox^,2> (NumRow, NumCol) ;
          
    MatrixA_data = gcnew array<double,2> (NumRow, NumCol) ;
    MatrixB_data = gcnew array<double,2> (NumRow, NumCol) ;
    MatrixC_data = gcnew array<double,2> (NumRow, NumCol) ;
        
    StartPoint.X = 16 ;
    StartPoint.Y = 54 ;

    TextboxLength = 38 ;
    TextboxHeight = 20 ;

    SetTextBoxPositionMatrixA() ;      
    SetTextBoxPositionMatrixB() ;

    labelPlusSign->Location = System::Drawing::Point(StartPoint.X - 30, 
                                                     (StartPoint.Y + 24) );
    SetTextBoxPositionMatrixC() ;
    labelEqualSign->Location = System::Drawing::Point(StartPoint.X - 30, 
                                                      (StartPoint.Y + 24) );
  }

  /* *************************** */
  void SetTextBoxPositionMatrixA()
  {
    for(int i=0; i<NumRow; i++) 
    {
      for(int j=0; j<NumCol; j++)  
      {         
        TextBoxMatrixA[i,j] = gcnew System::Windows::Forms::TextBox();
        TextBoxMatrixA[i,j]->Location = System::Drawing::Point(
          StartPoint.X + (TextboxLength+2)*j, StartPoint.Y + (TextboxHeight+2)*i );
        TextBoxMatrixA[i,j]->Name = "textBoxA" ;
        TextBoxMatrixA[i,j]->Size = System::Drawing::Size(TextboxLength, TextboxHeight);
        TextBoxMatrixA[i,j]->Text = "0.0";
        this->Controls->Add(TextBoxMatrixA[i,j]) ;
      }
    }

  }

  /* *************************** */
  void SetTextBoxPositionMatrixB()
  {
    StartPoint.X = StartPoint.X + (NumRow*TextboxLength + 10) ;

    for(int i=0; i<NumRow; i++) 
    {
      for(int j=0; j<NumCol; j++)  
      {         
        TextBoxMatrixB[i,j] = gcnew System::Windows::Forms::TextBox();
        TextBoxMatrixB[i,j]->Location = System::Drawing::Point(
               StartPoint.X + (TextboxLength+2)*j, StartPoint.Y + (TextboxHeight+2)*i );
        TextBoxMatrixB[i,j]->Name = "textBoxB" ;
        TextBoxMatrixB[i,j]->Size = System::Drawing::Size(TextboxLength, TextboxHeight);
        TextBoxMatrixB[i,j]->Text = "0.0";
        this->Controls->Add(TextBoxMatrixB[i,j]) ;
      }
    }

  }

  /* *************************** */
  void SetTextBoxPositionMatrixC()
  {
    StartPoint.X = StartPoint.X + (NumRow*TextboxLength + 10) ;
    for(int i=0; i<NumRow; i++) 
    {
      for(int j=0; j<NumCol; j++)  
      {         
        TextBoxMatrixC[i,j] = gcnew System::Windows::Forms::TextBox();
        TextBoxMatrixC[i,j]->Location = System::Drawing::Point(
             StartPoint.X + (TextboxLength+2)*j, StartPoint.Y + (TextboxHeight+2)*i );
        TextBoxMatrixC[i,j]->Name = "textBox1";
        TextBoxMatrixC[i,j]->Size = System::Drawing::Size(TextboxLength, TextboxHeight);
        TextBoxMatrixC[i,j]->Text = "0.0";
        this->Controls->Add(TextBoxMatrixC[i,j]) ;
      }
    }

  }

  /* *************************** */
  void GetMatrixA()
  {
    int i, j;
    for( i=0; i<NumRow; i++) 
    {
      for( j=0; j<NumCol; j++)  
      {    
        MatrixA_data[i,j] = Convert::ToDouble(TextBoxMatrixA[i,j]->Text) ;
      }
    }

  }

  /* *************************** */
  void GetMatrixB()
  {
    int i, j;
    for( i=0; i<NumRow; i++) 
    {
      for( j=0; j<NumCol; j++)  
      {    
        MatrixB_data[i,j] = Convert::ToDouble(TextBoxMatrixB[i,j]->Text) ;
      }
    }

  }

  /* *************************** */
  void GetMatrixC() 
  {
    // calculate matrix multiplication
    MWNumericArray^ mw_A = gcnew MWNumericArray(MatrixA_data) ;
    MWNumericArray^ mw_B = gcnew MWNumericArray(MatrixB_data) ;
    MWNumericArray^ mw_C ;

    /* call an implemental function */
    PlusClass^ objMatlab = gcnew PlusClass() ;
    mw_C = (MWNumericArray^) objMatlab->myplus(mw_A, mw_B) ;      

    /* convert back to double  */
    MatrixC_data = (array<double,2>^) mw_C->ToArray(MWArrayComponent::Real) ;

    // display to GUI
    int i, j ;      
    for( i=0; i<NumRow; i++) 
    {
      for( j=0; j<NumCol; j++)  
      {  
        TextBoxMatrixC[i,j]->Text = MatrixC_data[i,j].ToString() ;
      }
    }

    labelCalcInfo->Text = "Calculation has done";

    /* free memory */
    MWArray::DisposeArray( (System::Object^)mw_A ) ;
    MWArray::DisposeArray( (System::Object^)mw_B ) ;
    MWArray::DisposeArray( (System::Object^)mw_C ) ;

  }

////////////////////
////////////////////
};
}

