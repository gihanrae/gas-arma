modded class SCR_CaptureAndHoldObjectiveDisplayObject
{
	protected ImageWidget m_wCaptureProgress;
	protected bool m_bProgressWidgetResolved;

	//------------------------------------------------------------------------------------------------
	protected void ResolveProgressWidget()
	{
		if (m_bProgressWidgetResolved)
			return;

		m_wCaptureProgress = ImageWidget.Cast(m_wRoot.FindAnyWidget("Icon_CaptureProgress"));
		m_bProgressWidgetResolved = true;
	}

	//------------------------------------------------------------------------------------------------
	protected override void UpdateImageState(Widget root, float timeSlice)
	{
		super.UpdateImageState(root, timeSlice);
		
		if (GetArea().IsEnemyApproaching())
		{
			m_wDistanceText.SetColor(Color.FromRGBA(220, 40, 40, 255));
		}

		else
			m_wDistanceText.SetColor(Color.White);
		

		ResolveProgressWidget();
		if (!m_wCaptureProgress)
			return;

		SCR_CaptureAndHoldArea area = GetArea();
		Faction capturingFaction = area.GetCapturingFaction();

		// Nobody is actively flipping ownership right now — hide the ring
		if (!capturingFaction)
		{
			m_wCaptureProgress.SetVisible(false);
			return;
		}

		m_wCaptureProgress.SetVisible(true);
		m_wCaptureProgress.SetMaskProgress(area.GetCaptureProgress01());
		m_wCaptureProgress.SetColor(capturingFaction.GetFactionColor());
	}
}