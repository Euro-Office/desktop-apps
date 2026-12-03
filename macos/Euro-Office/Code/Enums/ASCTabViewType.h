//
//  ASCTabViewType.h
//  ONLYOFFICE
//
//  Created by Alexander Yuzhin on 01.06.2020.
//  Copyright © 2020 Ascensio System SIA. All rights reserved.
//

// SPDX-FileCopyrightText: Euro-Office contributors
// Modified by Euro-Office contributors, see MODIFICATIONS.txt

#ifndef ASCTabViewType_h
#define ASCTabViewType_h

typedef NS_ENUM(NSUInteger, ASCTabViewType) {
    ASCTabViewTypeUnknown,
    ASCTabViewTypeOpening,
    ASCTabViewTypeDocument,
    ASCTabViewTypeSpreadsheet,
    ASCTabViewTypePresentation,
    ASCTabViewTypePdf,
    ASCTabViewTypeDraw,
    ASCTabViewTypePortal
};

#endif /* ASCTabViewType_h */
