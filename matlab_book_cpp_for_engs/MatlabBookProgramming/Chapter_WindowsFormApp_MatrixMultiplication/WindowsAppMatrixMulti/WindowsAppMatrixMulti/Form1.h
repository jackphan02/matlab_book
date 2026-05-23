#pragma once


namespace WindowsAppMatrixMulti {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

  using namespace MathWorks::MATLAB::NET::Arrays ;
  using namespace MathWorks::MATLAB::NET::Utility ;

  using namespace MultiplicationNameSpace ;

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
  private: System::Windows::Forms::Button^  btCalculation;
  private: System::Windows::Forms::Button^  btSetNumber;
  private: System::Windows::Forms::TextBox^  tbMatrixB_col;
  private: System::Windows::Forms::Label^  label2;
  private: System::Windows::Forms::Label^  label3;
  private: System::Windows::Forms::TextBox^  tbMatrixB_row;
  private: System::Windows::Forms::Label^  label4;
  private: System::Windows::Forms::TextBox^  tbMatrixA_col;
  private: System::Windows::Forms::Label^  lbMatrixA_col;
  private: System::Windows::Forms::Label^  lbMatrixA_row;
  private: System::Windows::Forms::TextBox^  tbMatrixA_row;
  private: System::Windows::Forms::Label^  label1;
  protected: 

    array<TextBox^,2>^ TextBoxMatrixA ;
    array<double,2>^ db_MatrixA  ;

    array<TextBox^,2>^ TextBoxMatrixB ;
    array<double,2>^ db_MatrixB  ;

    array<TextBox^,2>^ TextBoxMatrixC ;
    array<double,2>^ db_MatrixC  ;

    int NumRowMatricATextBox ;
    int NumColMatricATextBox ;

    int tbLength ;
    int tbHeight ;

    System::Drawing::Point StartPoint ;
    System::Drawing::Point StartPointMatrixB ;
    System::Drawing::Point StartPointMatrixC ;

    int NumRowMatrixBTextBox ;
    int NumColMatrixBTextBox ;

    int FormLength ;
    int FormHeight ;

    int NumRowMatriCTextBox ;
    int NumColMatriCTextBox ;

  protected: 

	private:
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
      this->btCalculation = (gcnew System::Windows::Forms::Button());
      this->btSetNumber = (gcnew System::Windows::Forms::Button());
      this->tbMatrixB_col = (gcnew System::Windows::Forms::TextBox());
      this->label2 = (gcnew System::Windows::Forms::Label());
      this->label3 = (gcnew System::Windows::Forms::Label());
      this->tbMatrixB_row = (gcnew System::Windows::Forms::TextBox());
      this->label4 = (gcnew System::Windows::Forms::Label());
      this->tbMatrixA_col = (gcnew System::Windows::Forms::TextBox());
      this->lbMatrixA_col = (gcnew System::Windows::Forms::Label());
      this->lbMatrixA_row = (gcnew System::Windows::Forms::Label());
      this->tbMatrixA_row = (gcnew System::Windows::Forms::TextBox());
      this->label1 = (gcnew System::Windows::Forms::Label());
      this->SuspendLayout();
      // 
      // labelCalcInfo
      // 
      this->labelCalcInfo->AutoSize = true;
      this->labelCalcInfo->Location = System::Drawing::Point(178, 366);
      this->labelCalcInfo->Name = L"labelCalcInfo";
      this->labelCalcInfo->Size = System::Drawing::Size(16, 13);
      this->labelCalcInfo->TabIndex = 38;
      this->labelCalcInfo->Text = L"...";
      // 
      // btCalculation
      // 
      this->btCalculation->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 
        8.25F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, 
        static_cast<System::Byte>(0)));
      this->btCalculation->Location = System::Drawing::Point(12, 348);
      this->btCalculation->Name = L"btCalculation";
      this->btCalculation->Size = System::Drawing::Size(140, 32);
      this->btCalculation->TabIndex = 37;
      this->btCalculation->Text = L"Calculation A*B";
      this->btCalculation->Click += gcnew System::EventHandler(
                                                  this, &Form1::btCalculation_Click);
      // 
      // btSetNumber
      // 
      this->btSetNumber->Location = System::Drawing::Point(246, 134);
      this->btSetNumber->Name = L"btSetNumber";
      this->btSetNumber->Size = System::Drawing::Size(80, 24);
      this->btSetNumber->TabIndex = 36;
      this->btSetNumber->Text = L"Set Number";
      this->btSetNumber->Click += gcnew System::EventHandler(
                                                  this, &Form1::btSetNumber_Click);
      // 
      // tbMatrixB_col
      // 
      this->tbMatrixB_col->Location = System::Drawing::Point(454, 115);
      this->tbMatrixB_col->Name = L"tbMatrixB_col";
      this->tbMatrixB_col->Size = System::Drawing::Size(48, 20);
      this->tbMatrixB_col->TabIndex = 35;
      this->tbMatrixB_col->Text = L"5";
      // 
      // label2
      // 
      this->label2->Font = (gcnew System::Drawing::Font(L"Arial", 8.25F, 
        System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, 
        static_cast<System::Byte>(0)));
      this->label2->Location = System::Drawing::Point(438, 91);
      this->label2->Name = L"label2";
      this->label2->Size = System::Drawing::Size(114, 16);
      this->label2->TabIndex = 34;
      this->label2->Text = L"number of column";
      // 
      // label3
      // 
      this->label3->Font = (gcnew System::Drawing::Font(L"Arial", 8.25F, 
        System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, 
        static_cast<System::Byte>(0)));
      this->label3->Location = System::Drawing::Point(342, 91);
      this->label3->Name = L"label3";
      this->label3->Size = System::Drawing::Size(90, 16);
      this->label3->TabIndex = 33;
      this->label3->Text = L"number of row";
      // 
      // tbMatrixB_row
      // 
      this->tbMatrixB_row->Location = System::Drawing::Point(358, 115);
      this->tbMatrixB_row->Name = L"tbMatrixB_row";
      this->tbMatrixB_row->ReadOnly = true;
      this->tbMatrixB_row->Size = System::Drawing::Size(40, 20);
      this->tbMatrixB_row->TabIndex = 32;
      // 
      // label4
      // 
      this->label4->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, 
        System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, 
        static_cast<System::Byte>(0)));
      this->label4->Location = System::Drawing::Point(374, 59);
      this->label4->Name = L"label4";
      this->label4->Size = System::Drawing::Size(112, 23);
      this->label4->TabIndex = 31;
      this->label4->Text = L"Matrix B";
      this->label4->TextAlign = System::Drawing::ContentAlignment::TopCenter;
      // 
      // tbMatrixA_col
      // 
      this->tbMatrixA_col->Location = System::Drawing::Point(166, 115);
      this->tbMatrixA_col->Name = L"tbMatrixA_col";
      this->tbMatrixA_col->Size = System::Drawing::Size(48, 20);
      this->tbMatrixA_col->TabIndex = 30;
      this->tbMatrixA_col->Text = L"5";
      this->tbMatrixA_col->TextChanged += gcnew System::EventHandler(
        this, &Form1::tbMatrixA_col_TextChanged);
      // 
      // lbMatrixA_col
      // 
      this->lbMatrixA_col->Font = (gcnew System::Drawing::Font(L"Arial", 8.25F, 
        System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, 
        static_cast<System::Byte>(0)));
      this->lbMatrixA_col->Location = System::Drawing::Point(150, 91);
      this->lbMatrixA_col->Name = L"lbMatrixA_col";
      this->lbMatrixA_col->Size = System::Drawing::Size(120, 16);
      this->lbMatrixA_col->TabIndex = 29;
      this->lbMatrixA_col->Text = L"number of column";
      // 
      // lbMatrixA_row
      // 
      this->lbMatrixA_row->Font = (gcnew System::Drawing::Font(L"Arial", 8.25F, 
        System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, 
        static_cast<System::Byte>(0)));
      this->lbMatrixA_row->Location = System::Drawing::Point(50, 91);
      this->lbMatrixA_row->Name = L"lbMatrixA_row";
      this->lbMatrixA_row->Size = System::Drawing::Size(94, 16);
      this->lbMatrixA_row->TabIndex = 28;
      this->lbMatrixA_row->Text = L"number of row";
      // 
      // tbMatrixA_row
      // 
      this->tbMatrixA_row->Location = System::Drawing::Point(70, 115);
      this->tbMatrixA_row->Name = L"tbMatrixA_row";
      this->tbMatrixA_row->Size = System::Drawing::Size(40, 20);
      this->tbMatrixA_row->TabIndex = 27;
      this->tbMatrixA_row->Text = L"7";
      // 
      // label1
      // 
      this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, 
        System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, 
        static_cast<System::Byte>(0)));
      this->label1->Location = System::Drawing::Point(86, 59);
      this->label1->Name = L"label1";
      this->label1->Size = System::Drawing::Size(112, 23);
      this->label1->TabIndex = 26;
      this->label1->Text = L"Matrix A";
      this->label1->TextAlign = System::Drawing::ContentAlignment::TopCenter;
      // 
      // Form1
      // 
      this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
      this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
      this->ClientSize = System::Drawing::Size(602, 528);
      this->Controls->Add(this->labelCalcInfo);
      this->Controls->Add(this->btCalculation);
      this->Controls->Add(this->btSetNumber);
      this->Controls->Add(this->tbMatrixB_col);
      this->Controls->Add(this->label2);
      this->Controls->Add(this->label3);
      this->Controls->Add(this->tbMatrixB_row);
      this->Controls->Add(this->label4);
      this->Controls->Add(this->tbMatrixA_col);
      this->Controls->Add(this->lbMatrixA_col);
      this->Controls->Add(this->lbMatrixA_row);
      this->Controls->Add(this->tbMatrixA_row);
      this->Controls->Add(this->label1);
      this->Name = L"Form1";
      this->Text = L"Form1";
      this->ResumeLayout(false);
      this->PerformLayout();

    }
#pragma endregion
  /* *************************** */
  /* *************************** */
  /* *************************** */
  void InitMatrixes() 
  {
    StartPoint.X = 16 ;
    StartPoint.Y = 202 ;

    NumRowMatricATextBox = 5 ;
    NumColMatricATextBox = 7 ;

    NumRowMatrixBTextBox = NumColMatricATextBox ;
    NumColMatrixBTextBox = 4 ;

    NumRowMatriCTextBox = NumRowMatricATextBox ;
    NumColMatriCTextBox = NumColMatrixBTextBox ;

    tbLength = 38 ;
    tbHeight = 20 ;

    int adistance = 50 ;
    // = length of A + a distance
    StartPointMatrixB.X = StartPoint.X + (NumColMatricATextBox)*(tbLength+2) 
                                                                   - 2 + adistance ;
    StartPointMatrixB.Y = StartPoint.Y ;

    int lbMatrixBlength = (NumColMatrixBTextBox)*(tbLength+2) - 2; 
    FormLength = StartPointMatrixB.X + lbMatrixBlength + adistance ;
    FormHeight = 500 ;

    TextBoxMatrixA = gcnew array<TextBox^,2> (NumRowMatricATextBox, NumColMatricATextBox) ;
    db_MatrixA     = gcnew array<double,2>   (NumRowMatricATextBox, NumColMatricATextBox) ;

    TextBoxMatrixB = gcnew array<TextBox^,2> (NumRowMatrixBTextBox, NumColMatrixBTextBox) ;
    db_MatrixB     = gcnew array<double,2>   (NumRowMatrixBTextBox, NumColMatrixBTextBox) ;

    TextBoxMatrixC = gcnew array<TextBox^,2> (NumRowMatriCTextBox, NumColMatriCTextBox) ;
    db_MatrixC     = gcnew array<double,2>   (NumRowMatriCTextBox, NumColMatriCTextBox) ;

    SetProperty() ;
  }

  /* ************************************ */
  void SetTextBoxMatrixA() 
  {
    for(int i=0; i<NumRowMatricATextBox; i++) 
    {
      for(int j=0; j<NumColMatricATextBox; j++)  
      {         
        TextBoxMatrixA[i,j] = gcnew System::Windows::Forms::TextBox();
        TextBoxMatrixA[i,j]->Location = System::Drawing::Point(
               StartPoint.X + (tbLength+2)*j, StartPoint.Y + (tbHeight+2)*i );
        TextBoxMatrixA[i,j]->Name = "textBox1";
        TextBoxMatrixA[i,j]->Size = System::Drawing::Size(tbLength, tbHeight);
        TextBoxMatrixA[i,j]->TabIndex = i;
        TextBoxMatrixA[i,j]->Text = "0.0";
        this->Controls->Add(TextBoxMatrixA[i,j]) ;
      }
    }
  }

  /* ************************************ */
  void SetLabelMatrixA() 
  {    
    Label^ lbMatrixA = gcnew System::Windows::Forms::Label();

    int lbMatrixAlength = (NumColMatricATextBox)*(tbLength+2) - 2;
    lbMatrixA->Font = (gcnew System::Drawing::Font(
      L"Arial", 9.75F, System::Drawing::FontStyle::Bold, 
      System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));

    lbMatrixA->Location = System::Drawing::Point(StartPoint.X, StartPoint.Y - 40);
    lbMatrixA->Size = System::Drawing::Size(lbMatrixAlength, 28);
    lbMatrixA->Name = "lbMatrixA";
    lbMatrixA->Text = "Matrix A";
    lbMatrixA->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;

    this->Controls->Add(lbMatrixA) ;
  }

  /* ************************************ */
  void SetLabelMatrixB() 
  {
    Label^ lbMatrixB = gcnew System::Windows::Forms::Label();
    lbMatrixB->Font = (gcnew System::Drawing::Font(
      L"Arial", 9.75F, System::Drawing::FontStyle::Bold, 
      System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));

    // row B = col A
    int lbMatrixBlength = (NumColMatrixBTextBox)*(tbLength+2) - 2; ;
    lbMatrixB->Location = System::Drawing::Point(StartPointMatrixB.X, 
                                                  StartPoint.Y - 40);
    lbMatrixB->Size = System::Drawing::Size(lbMatrixBlength, 28);
    lbMatrixB->Name = "lbMatrixB";
    lbMatrixB->Text = "Matrix B";

    lbMatrixB->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
    this->Controls->Add(lbMatrixB) ;
  }

  /* ************************************ */
  void SetLabelMatrixC() 
  {
    Label^ lbMatrixC = gcnew System::Windows::Forms::Label();
    lbMatrixC->Font = (gcnew System::Drawing::Font(
      L"Arial", 9.75F, System::Drawing::FontStyle::Bold, 
      System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));

    // row B = col A
    int lbMatrixClength = (NumColMatriCTextBox)*(tbLength+2) - 2; ;
    lbMatrixC->Location = System::Drawing::Point(
                    StartPointMatrixC.X, StartPointMatrixC.Y - 40);
    lbMatrixC->Size = System::Drawing::Size(lbMatrixClength, 28);
    lbMatrixC->Name = "lbMatrixC";
    lbMatrixC->Text = "Matrix C";

    lbMatrixC->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
    this->Controls->Add(lbMatrixC) ;
  }

  /* ************************************ */
  void SetTextBoxMatrixB() 
  {
    for(int i=0; i<NumRowMatrixBTextBox; i++) 
    {
      for(int j=0; j<NumColMatrixBTextBox; j++)  
      {       
        TextBoxMatrixB[i,j] = gcnew System::Windows::Forms::TextBox();
        TextBoxMatrixB[i,j]->Location = System::Drawing::Point(
         StartPointMatrixB.X + (tbLength+2)*j, StartPointMatrixB.Y + (tbHeight+2)*i );
        TextBoxMatrixB[i,j]->Name = "textBox2";
        TextBoxMatrixB[i,j]->Size = System::Drawing::Size(tbLength, tbHeight);
        TextBoxMatrixB[i,j]->TabIndex = i;
        TextBoxMatrixB[i,j]->Text = "0.0";
        this->Controls->Add(TextBoxMatrixB[i,j]) ;
      }
    }
  }

  /* ************************************ */
  void SetTextBoxMatrixC() 
  {
    for(int i=0; i<NumRowMatriCTextBox; i++) 
    {
      for(int j=0; j<NumColMatriCTextBox; j++)  
      {       
        TextBoxMatrixC[i,j] = gcnew System::Windows::Forms::TextBox();
        TextBoxMatrixC[i,j]->Location = System::Drawing::Point(StartPointMatrixC.X
                         + (tbLength+2)*j, StartPointMatrixC.Y + (tbHeight+2)*i );
        TextBoxMatrixC[i,j]->Name = "textBox2";
        TextBoxMatrixC[i,j]->Size = System::Drawing::Size(tbLength, tbHeight);
        TextBoxMatrixC[i,j]->TabIndex = i;
        TextBoxMatrixC[i,j]->Text = "0.0";
        TextBoxMatrixC[i,j]->ReadOnly = true;
        this->Controls->Add(TextBoxMatrixC[i,j]) ;
      }
    }
  }

  /* ************************************ */
  void SetProperty() 
  {
    this->Controls->Clear() ; 
    tbLength = 38 ;
    tbHeight = 20 ;

    int adistance = 50 ;
    // = length of A + a distance
    StartPointMatrixB.X = StartPoint.X + (NumColMatricATextBox)*(tbLength+2) 
                                                                    - 2 + adistance ;
    StartPointMatrixB.Y = StartPoint.Y ;

    int lbMatrixBlength = (NumColMatrixBTextBox)*(tbLength+2) - 2; 

    StartPointMatrixC.X = StartPoint.X ;
    int aheight_A = StartPoint.Y + (NumRowMatricATextBox)*(tbHeight+2)+ 3*adistance ;
    int aheight_B = StartPoint.Y + (NumRowMatrixBTextBox)*(tbHeight+2)+ 3*adistance ;
    
    int aheight = Math::Max(aheight_A, aheight_B) ;
    StartPointMatrixC.Y = aheight ;

    // reset form size
    InitializeComponent();
    tbMatrixA_row->Text = NumRowMatricATextBox.ToString() ;
    tbMatrixA_col->Text = NumColMatricATextBox.ToString() ;

    tbMatrixB_row->Text = NumRowMatrixBTextBox.ToString() ;
    tbMatrixB_col->Text = NumColMatrixBTextBox.ToString() ;

    NumRowMatriCTextBox = NumRowMatricATextBox ;
    NumColMatriCTextBox = NumColMatrixBTextBox ;
    
    SetLabelMatrixA() ;
    SetLabelMatrixB() ;
    SetLabelMatrixC() ;

    
    SetTextBoxMatrixA() ;
    SetTextBoxMatrixB() ;
    SetTextBoxMatrixC() ;
    

    FormLength = StartPointMatrixB.X + lbMatrixBlength + adistance ;
    FormHeight = StartPointMatrixC.Y + NumRowMatriCTextBox*(tbHeight+2) + adistance;

    FormLength = Math::Max(544, FormLength) ;
    this->ClientSize = System::Drawing::Size(FormLength, FormHeight);

    this->Refresh() ;
  }

  /* ************************************ */
  void GetMatrixA() 
  {
    int rowA, colA ;

    rowA = Convert::ToInt32(tbMatrixA_row->Text);
    colA = Convert::ToInt32(tbMatrixA_col->Text);
    int i, j ;

    for( i=0; i<NumRowMatricATextBox; i++) 
    {
      for( j=0; j<NumColMatricATextBox; j++)  
      {    
        db_MatrixA[i,j] = Convert::ToDouble(TextBoxMatrixA[i,j]->Text) ;
      }
    }

  }

  /* ************************************ */
  void GetMatrixB() 
  {
    int rowB, colB ;
    rowB = Convert::ToInt32(tbMatrixB_row->Text);
    colB = Convert::ToInt32(tbMatrixB_col->Text);

    int i, j ;

    for( i=0; i<NumRowMatrixBTextBox; i++) 
    {
      for( j=0; j<NumColMatrixBTextBox; j++)  
      {    
        db_MatrixB[i,j] = Convert::ToDouble(TextBoxMatrixB[i,j]->Text) ;
      }
    }
  }

  /* ************************************ */
  void GetMatrixC() 
  {
    // calculate matrix multiplication
    MWNumericArray^ mw_A = gcnew MWNumericArray(db_MatrixA) ;
    MWNumericArray^ mw_B = gcnew MWNumericArray(db_MatrixB) ;
    MWNumericArray^ mw_C ;

    /* call an implemental function */
    Multiplication^ objMatlab = gcnew Multiplication() ;
    mw_C = (MWNumericArray^) objMatlab->mymtimes(mw_A, mw_B) ;      

    /* convert back to double  */
    db_MatrixC = (array<double,2>^) mw_C->ToArray(MWArrayComponent::Real) ;

    // display to GUI
    int i, j ;      
    for( i=0; i<NumRowMatriCTextBox; i++) 
    {
      for( j=0; j<NumColMatriCTextBox; j++)  
      {  
        TextBoxMatrixC[i,j]->Text = db_MatrixC[i,j].ToString() ;
      }
    }

    /* free memory */
    MWArray::DisposeArray( (System::Object^)mw_A ) ;
    MWArray::DisposeArray( (System::Object^)mw_B ) ;
    MWArray::DisposeArray( (System::Object^)mw_C ) ;

  }

  /* ************************************ */
  private: System::Void btSetNumber_Click(System::Object^  sender, 
                                            System::EventArgs^  e) {

    int rowA, colA ;
    int rowB, colB ;

    try {
      rowA = Convert::ToInt32(tbMatrixA_row->Text);
      colA = Convert::ToInt32(tbMatrixA_col->Text);

      rowB = Convert::ToInt32(tbMatrixB_row->Text);
      colB = Convert::ToInt32(tbMatrixB_col->Text);
    }
    catch (...){
      MessageBox::Show("Please enter the number") ;
      return ;
    }

    NumRowMatricATextBox = rowA ;
    NumColMatricATextBox = colA ;

    NumRowMatrixBTextBox = NumColMatricATextBox ;
    NumColMatrixBTextBox = colB ;

    NumRowMatriCTextBox = NumRowMatricATextBox ;
    NumColMatriCTextBox = NumColMatrixBTextBox ;

    try {
      SetProperty();
    }
    catch (...) { 
      MessageBox::Show("This is an example for matrix multiplication C = A*B," + 
                        "with max of A = 5x7 and B = 7x4");
    } 

   }

  /* ****************************** */
  private: System::Void btCalculation_Click(System::Object^  sender, 
                                                       System::EventArgs^  e) {

    ////////// get matrix A /////////////
    try {
      GetMatrixA() ;
    }
    catch(...) {
      MessageBox::Show("Data in Matrix A is not valid") ;
      return ;
    }
           
    ////////// get matrix B /////////////
    try {
      GetMatrixB() ;
    }
    catch(...) {
      MessageBox::Show("Data in Matrix B is not valid") ;
      return ;
    }

        
    this->labelCalcInfo->Text = "Calculation is in process. Please wait.";
    this->Invalidate() ;
    this->Refresh() ;
      
    /////////////// calculate matrix C ////////////
    GetMatrixC() ;

    labelCalcInfo->Text = "Calculation has done";
         
  }
  /* ****************************** */
  private: System::Void tbMatrixA_col_TextChanged(System::Object^  sender, 
                                                   System::EventArgs^  e) {
    
    tbMatrixB_row->Text = tbMatrixA_col->Text ;
  }

/* ****************************** */
/* ****************************** */
/* ****************************** */

};
}

