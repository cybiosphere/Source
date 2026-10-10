// AttractorDlg.cpp : implementation file
//

#include "stdafx.h"
#include "cybiosphere.h"
#include "AttractorDlg.h"
#include <afxcmn.h>
#include "CBrain.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// AttractorDlg dialog

CAttractorDlg::CAttractorDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAttractorDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CAttractorDlg)
	//}}AFX_DATA_INIT
		// initialize stored values
		m_selectedIdentificationType = IDENTIFICATION_NEUTRAL;
		m_optionResetValueStored = false;
		m_optionFollowValueStored = false;
		m_sliderValue = 0;
		m_selectedLayer = 1; // default to Floor
}

IdentificationType_e CAttractorDlg::GetIdentificationType() const
{
		return m_selectedIdentificationType;
}

int CAttractorDlg::GetSliderValue()
{
		// Return the tracked slider integer value
		return m_sliderValue;
}

bool CAttractorDlg::GetOptionReset() const
{
		return m_optionResetValueStored;
}

bool CAttractorDlg::GetOptionFollow() const
{
		return m_optionFollowValueStored;
}

int CAttractorDlg::GetLayer() const
{
		return m_selectedLayer;
}

void CAttractorDlg::OnOK()
{
		// store current values so they remain available after dialog is closed
		int sel = m_comboIdentificationType.GetCurSel();
		m_selectedIdentificationType = (IdentificationType_e)((sel >= 0) ? sel : 0);
		m_optionResetValueStored = (m_checkOptionReset.GetCheck() == BST_CHECKED);
		m_optionFollowValueStored = (m_checkOptionFollow.GetCheck() == BST_CHECKED);
		// store layer selection
		int layerSel = m_comboLayer.GetCurSel();
		m_selectedLayer = (layerSel >= 0) ? layerSel : 1;
		// slider value already tracked in m_sliderValue

		CDialog::OnOK();
}

void CAttractorDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAttractorDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAttractorDlg, CDialog)
	//{{AFX_MSG_MAP(CAttractorDlg)
		ON_WM_HSCROLL()
		//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CAttractorDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

		// Create combo box for IdentificationType labels
		CRect rect;
		GetClientRect(&rect);

		// compute dropdown height to fit all identification types (with a reasonable max)
		int nbId = IDENTIFICATION_NUMBER_TYPE;
		const int perItemH = 30; // approx item height in pixels
		const int maxDropH = 600;
		int dropH = nbId * perItemH + 10;
		if (dropH > maxDropH) dropH = maxDropH;
		CRect rCombo(10, 10, 230, 10 + dropH);
		m_comboIdentificationType.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_TABSTOP,
																		 rCombo, this, IDC_COMBO_IDTYPE);
		// ensure dropped width can show long labels
		m_comboIdentificationType.SetDroppedWidth(320);
		// populate using CBrain::getIdentificationLabel
		CBrain tmpBrain;
		for (int i = 0; i < IDENTIFICATION_NUMBER_TYPE; ++i)
		{
			CString sLabel(tmpBrain.getIdentificationLabel(i).c_str());
			m_comboIdentificationType.AddString(sLabel);
		}
		m_comboIdentificationType.SetCurSel(0);

		// Layer combo (Undground:0, Floor:1, Over ground:2)
		int nbLayer = 3;
		int dropHLayer = nbLayer * perItemH + 6;
		CRect rLayer(240, 10, 420, 10 + dropHLayer);
		m_comboLayer.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_TABSTOP,
												rLayer, this, IDC_COMBO_LAYER);
		m_comboLayer.SetDroppedWidth(220);
		m_comboLayer.AddString(_T("Underground"));
		m_comboLayer.AddString(_T("Floor"));
		m_comboLayer.AddString(_T("Over ground"));
		// set default selection
		m_comboLayer.SetCurSel(m_selectedLayer);

		// Slider and edit box
		CRect rSlider(10, 70, 230, 100);
		m_sliderCtrl.Create(WS_CHILD | WS_VISIBLE | TBS_HORZ | WS_TABSTOP, rSlider, this, IDC_SLIDER_VALUE);
		// slider range changed to allow negative values
		m_sliderCtrl.SetRange(-100, 100);
		m_sliderCtrl.SetTicFreq(10);
		m_sliderCtrl.SetPos(0);

		// initialize tracked slider value
		m_sliderValue = 0;

		CRect rEdit(240, 70, 300, 100);
		m_editValue.Create(WS_CHILD | WS_VISIBLE | WS_BORDER | ES_READONLY | WS_TABSTOP,
											 rEdit, this, IDC_EDIT_VALUE);
		CString sValue;
		sValue.Format("%d", m_sliderValue);
		m_editValue.SetWindowText(sValue);

		// Two checkboxes
		CRect rChk1(10, 110, 230, 130);
		m_checkOptionReset.Create(_T("Clean original level"), WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX | WS_TABSTOP,
												 rChk1, this, IDC_CHECK_OPTION1);

		CRect rChk2(10, 140, 230, 160);
		m_checkOptionFollow.Create(_T("Follow mode"), WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX | WS_TABSTOP,
												 rChk2, this, IDC_CHECK_OPTION2);

		return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CAttractorDlg message handlers

void CAttractorDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
		if ((CWnd*)pScrollBar == (CWnd*)&m_sliderCtrl || pScrollBar == (CScrollBar*)&m_sliderCtrl)
		{
				int pos = 0;
				if (m_sliderCtrl.GetSafeHwnd() != NULL)
				{
						// get current position from control
						pos = static_cast<int>(::SendMessage(m_sliderCtrl.GetSafeHwnd(), TBM_GETPOS, 0, 0));
				}
				m_sliderValue = pos;
				CString s;
				s.Format("%d", pos);
				m_editValue.SetWindowText(s);
		}
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}
