modded class SCR_CaptureAndHoldManager
{
	protected float m_fWinCheckInterval = 1.0;
	protected float m_fTimeSinceLastWinCheck;

	//------------------------------------------------------------------------------------------------
	protected override void OnPostInit(IEntity owner)
	{
		super.OnPostInit(owner);

		// Base class only sets INIT — we add FRAME so we can poll each tick
		SetEventMask(owner, EntityEvent.INIT | EntityEvent.FRAME);
	}

	//------------------------------------------------------------------------------------------------
	override void EOnFrame(IEntity owner, float timeSlice)
	{
		super.EOnFrame(owner, timeSlice);

		if (!m_pGameMode || !m_pGameMode.IsMaster())
			return;

		m_fTimeSinceLastWinCheck += timeSlice;
		if (m_fTimeSinceLastWinCheck < m_fWinCheckInterval)
			return;

		m_fTimeSinceLastWinCheck = 0;
		CheckAllAreasOwnedBySameFaction();
	}

	//------------------------------------------------------------------------------------------------
	protected void CheckAllAreasOwnedBySameFaction()
	{
		if (m_aAreas.IsEmpty())
			return;

		Faction candidateOwner = m_aAreas[0].GetOwningFaction();
		if (!candidateOwner)
			return;

		foreach (SCR_CaptureAndHoldArea area : m_aAreas)
		{
			if (area.GetOwningFaction() != candidateOwner)
				return;
		}

		// All areas owned by the same faction
		SCR_GameModeEndData endData = SCR_GameModeEndData.CreateSimple();
		m_pGameMode.EndGameMode(endData);
	}
}