#if !defined(AFX_ATTRACTORDLG_INCLUDED_)
#define AFX_ATTRACTORDLG_INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CAttractorDlg.h : header file
//

#include "CBiotop.h"
#include "CBrain.h"

/////////////////////////////////////////////////////////////////////////////
// CAttractorDlg dialog

class CAttractorDlg : public CDialog
{
// Construction
public:
	CAttractorDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CAttractorDlg)
	enum { IDD = IDD_DIALOG_ATTRACTOR };
	//}}AFX_DATA

		// Control IDs for dynamically created controls
		enum {
			IDC_COMBO_IDTYPE = 15000,
			IDC_SLIDER_VALUE = 15001,
			IDC_EDIT_VALUE   = 15002,
			IDC_CHECK_OPTION1 = 15003,
			IDC_CHECK_OPTION2 = 15004,
			IDC_COMBO_LAYER = 15005
		};

		// Public getters for control values
		IdentificationType_e GetIdentificationType() const;
		int GetSliderValue();
		bool GetOptionReset() const;
		bool GetOptionFollow() const;
		int GetLayer() const;


	// Overrides
		// ClassWizard generated virtual function overrides
		//{{AFX_VIRTUAL(CAttractorDlg)
protected:
		virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
		//}}AFX_VIRTUAL

		// dynamic controls (protected)
		CComboBox    m_comboIdentificationType;
		CComboBox    m_comboLayer;
		CSliderCtrl  m_sliderCtrl;
		CEdit        m_editValue;
		CButton      m_checkOptionReset;
		CButton      m_checkOptionFollow;

		// tracked slider value (keeps current numeric value in sync with control)
		int m_sliderValue;

		// Stored values captured on dialog close so they remain available after DoModal()
		IdentificationType_e m_selectedIdentificationType;
		bool m_optionResetValueStored;
		bool m_optionFollowValueStored;
		// stored layer selection (0=Underground,1=Floor,2=Over ground)
		int m_selectedLayer;
	// 
	// Generated message map functions
	//{{AFX_MSG(CAttractorDlg)
	virtual BOOL OnInitDialog();
		afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
		virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#endif // !defined(AFX_ATTRACTORDLG_INCLUDED_)
