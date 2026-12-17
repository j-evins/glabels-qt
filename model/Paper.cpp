//  Paper.cpp
//
//  Copyright (C) 2013-2026  Jaye Evins <evins@snaught.com>
//
//  This file is part of gLabels-qt.
//
//  gLabels-qt is free software: you can redistribute it and/or modify
//  it under the terms of the GNU General Public License as published by
//  the Free Software Foundation, either version 3 of the License, or
//  (at your option) any later version.
//
//  gLabels-qt is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU General Public License for more details.
//
//  You should have received a copy of the GNU General Public License
//  along with gLabels-qt.  If not, see <http://www.gnu.org/licenses/>.
//


#include "Paper.hpp"

#include "StrUtil.hpp"


namespace glabels::model
{

        Paper::Paper( const QString& id,
                      const QString& name,
                      Distance       width,
                      Distance       height,
                      const QString& pwgClass,
                      Type           type )
                : mId(id),
                  mName(name),
                  mWidth(width),
                  mHeight(height),
                  mPwgClass(pwgClass),
                  mType(type)
        {
                // empty
        }


        QString Paper::id() const
        {
                return mId;
        }


        QString Paper::name() const
        {
                return mName;
        }


        Distance Paper::width() const
        {
                return mWidth;
        }


        Distance Paper::height() const
        {
                return mHeight;
        }


        QString Paper::pwgClass() const
        {
                return mPwgClass;
        }


        Paper::Type Paper::type() const
        {
                return mType;
        }


        QString Paper::description( Units units ) const
        {
                QString typeStr;
                switch ( mType )
                {
                case ENVELOPE: typeStr = tr("Envelope"); break;
                case ROLL:     typeStr = tr("Roll");     break;
                default:       typeStr = tr("Sheet");    break;
                }

                if ( mType != ROLL )
                {
                        if ( units.toEnum() == Units::IN )
                        {
                                QString wStr = StrUtil::formatFraction( mWidth.in() );
                                QString hStr = StrUtil::formatFraction( mHeight.in() );

                                return QString("%1: %2 x %3 %4")
                                        .arg(typeStr)
                                        .arg(wStr)
                                        .arg(hStr)
                                        .arg(units.toTrName());
                        }
                        else
                        {
                                return QString("%1: %2 x %3 %4")
                                        .arg(typeStr)
                                        .arg(mWidth.inUnits(units), 0, 'g', 5)
                                        .arg(mHeight.inUnits(units), 0, 'g', 5)
                                        .arg(units.toTrName());
                        }
                }
                else
                {
                        return typeStr;
                }
        }


        bool Paper::isSizeIso() const
        {
                return mPwgClass == "iso";
        }


        bool Paper::isSizeUs() const
        {
                return mPwgClass == "na";
        }

}
