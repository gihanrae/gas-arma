[EntityEditorProps(category: "GameScripted/GameMode", description: "Sphere trigger that warns the owning faction when a hostile faction enters.")]
class SCR_EnemyProximityWarningAreaClass : SCR_CaptureAreaClass
{
}

class SCR_EnemyProximityWarningArea : SCR_CaptureArea
{
	protected static ref array<SCR_EnemyProximityWarningArea> s_aAllWarningAreas = new array<SCR_EnemyProximityWarningArea>();

	protected ref set<Faction> m_HostileFactionsInside = new set<Faction>();
	protected SCR_FactionAffiliationComponent m_HomeFactionComponent;

	//------------------------------------------------------------------------------------------------
	bool IsEnemyNearby()
	{
		return !m_HostileFactionsInside.IsEmpty();
	}

	//------------------------------------------------------------------------------------------------
	protected override void OnInit(IEntity owner)
	{
		super.OnInit(owner);

		m_HomeFactionComponent = SCR_FactionAffiliationComponent.Cast(owner.FindComponent(SCR_FactionAffiliationComponent));
		s_aAllWarningAreas.Insert(this);
	}

	//------------------------------------------------------------------------------------------------
	protected void ~SCR_EnemyProximityWarningArea()
	{
		s_aAllWarningAreas.RemoveItem(this);
	}

	//------------------------------------------------------------------------------------------------
	protected Faction GetHomeFaction()
	{
		if (!m_HomeFactionComponent)
			return null;

		return m_HomeFactionComponent.GetAffiliatedFaction();
	}

	//------------------------------------------------------------------------------------------------
	//! Finds the registered warning sphere closest to the given world position.
	static SCR_EnemyProximityWarningArea FindClosestTo(vector worldPos, float maxDistance = 300)
	{
		SCR_EnemyProximityWarningArea closest;
		float closestDistSq = maxDistance * maxDistance;

		foreach (SCR_EnemyProximityWarningArea area : s_aAllWarningAreas)
		{
			if (!area)
				continue;

			float distSq = vector.DistanceSq(area.GetOrigin(), worldPos);
			if (distSq < closestDistSq)
			{
				closestDistSq = distSq;
				closest = area;
			}
		}

		return closest;
	}

	//------------------------------------------------------------------------------------------------
	protected override void OnCharacterEntered(Faction faction, SCR_ChimeraCharacter character)
	{
		super.OnCharacterEntered(faction, character);

		Faction homeFaction = GetHomeFaction();
		if (!homeFaction || !faction || faction == homeFaction || homeFaction.IsFactionFriendly(faction))
			return;

		m_HostileFactionsInside.Insert(faction);
	}

	//------------------------------------------------------------------------------------------------
	protected override void OnCharacterExit(Faction faction, SCR_ChimeraCharacter character)
	{
		super.OnCharacterExit(faction, character);

		if (GetOccupantsCount(faction) == 0)
			m_HostileFactionsInside.RemoveItem(faction);
	}
}