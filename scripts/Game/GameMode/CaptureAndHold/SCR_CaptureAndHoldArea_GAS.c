modded class SCR_CaptureAndHoldArea
{
	protected SCR_EnemyProximityWarningArea m_WarningArea;
	protected bool m_bWarningAreaResolved;

	//------------------------------------------------------------------------------------------------
	protected void ResolveWarningArea()
	{
		if (m_bWarningAreaResolved)
			return;

		m_WarningArea = SCR_EnemyProximityWarningArea.FindClosestTo(GetOrigin());

		if (m_WarningArea)
			m_bWarningAreaResolved = true;
	}

	bool IsEnemyApproaching()
	{
		ResolveWarningArea();

		if (!m_WarningArea)
			return false;

		return m_WarningArea.IsEnemyNearby();
	}
}